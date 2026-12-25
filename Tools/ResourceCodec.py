"""Overlay named rows on the original binary format. Record counts and indices are structural."""
from pathlib import Path
import csv
import io
import json
import re
import struct


def ReadNumbers(PathName):
    Result = {}

    for LineNumber, Line in enumerate(PathName.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not Line.strip() or Line.lstrip().startswith("#"):
            continue

        Key, Separator, Content = Line.partition(": ")

        if not Separator or not re.fullmatch(r"[A-Z]\w*(?:\.[A-Z]\w*)?", Key) or Key in Result:
            raise ValueError(f"{PathName}:{LineNumber} invalid or duplicate key {Key}")

        try:
            Result[Key] = json.loads(Content)
        except ValueError as Error:
            raise ValueError(f"{PathName}:{LineNumber} invalid numeric row {Key}") from Error

    return Result


def ReadStrings(PathName):
    Result = {}

    with PathName.open(encoding="utf-8-sig", newline="") as Source:
        Rows = csv.reader(Source, strict=True)

        if next(Rows) != ["Key", "Text"]:
            raise ValueError(f"{PathName} expected Key,Text")

        for Key, Text in Rows:
            if not re.fullmatch(r"[A-Z]\w*", Key, re.ASCII) or Key in Result or "\0" in Text:
                raise ValueError(f"{PathName} invalid or duplicate key {Key}")

            Result[Key] = Text

    return Result


class ResourceRows:
    Formats = {"B": ">b", "U": ">B", "S": ">h", "I": ">i", "F": ">B"}

    def __init__(self, Folder, Group, Data):
        self.Source = io.BytesIO(Data)
        self.Output = bytearray()
        self.Group = Group
        Numbers = Folder / (Group + ".yaml")
        Labels = Folder / (Group + ".csv")
        self.Numbers = ReadNumbers(Numbers) if Numbers.exists() else {}
        self.Text = ReadStrings(Labels) if Labels.exists() else {}

    def Read(self, Count):
        Result = self.Source.read(Count)

        if len(Result) != Count:
            raise ValueError(f"{self.Group} truncated resource")

        return Result

    def Count(self, Format="S"):
        Raw = self.Read(struct.calcsize(self.Formats[Format]))
        self.Output.extend(Raw)
        return struct.unpack(self.Formats[Format], Raw)[0]

    def Finish(self):
        if self.Source.read(1) or self.Numbers or self.Text:
            raise ValueError(f"{self.Group} unconsumed resource data or unknown keys")

        return bytes(self.Output)

    def String(self, Key, Format):
        if Format == "M":
            self.Read(int.from_bytes(self.Read(2), "big"))
            Units = self.Text.pop(Key).encode("utf-16-be")
            Bytes = b"".join(chr(Unit).encode("utf-8", "surrogatepass") for Unit, in struct.iter_unpack(">H", Units))
            Bytes = Bytes.replace(b"\x00", b"\xc0\x80")
            self.Output.extend(struct.pack(">H", len(Bytes)))
        else:
            self.Read(self.Read(1)[0] * 2)
            Bytes = self.Text.pop(Key).encode("utf-16-be")
            self.Output.extend(struct.pack(">B", len(Bytes) // 2))

        self.Output.extend(Bytes)

    def Row(self, Key, Layout):
        IntegerCount = len(Layout.replace("M", "").replace("T", ""))
        Values = self.Numbers.pop(Key) if IntegerCount else []

        if not isinstance(Values, list) or len(Values) != IntegerCount:
            raise ValueError(f"{self.Group}.{Key} expected {IntegerCount} columns")

        if self.Group == "OfflineGrants" and (Values[1] <= 0 or Values[2] <= 0):
            raise ValueError(f"{Key} requires a positive increment and threshold")

        Position = 0
        Label = 0

        for Field in Layout:
            if Field in "MT":
                Label += 1
                self.String(Key + "Text" + str(Label), Field)
                continue

            Format = self.Formats[Field]
            self.Read(struct.calcsize(Format))
            Number = Values[Position]
            Position += 1

            if type(Number) is not int or Field == "F" and Number not in (0, 1):
                raise ValueError(f"{self.Group}.{Key} invalid field {Position}")

            try:
                self.Output.extend(struct.pack(Format, Number))
            except struct.error as Error:
                raise ValueError(f"{self.Group}.{Key} field {Position} out of range") from Error

    def Array(self, Key, Field, Depth):
        Count = self.Count()

        if Depth == 1:
            self.Row(Key, Field * Count)
            return

        for Index in range(Count):
            self.Array(f"{Key}Row{Index}", Field, Depth - 1)


def CompileResource(Folder, Name, Data):
    Groups = {
        "gamesecret": ("Guide", "T", 2), "rolejump": ("JumpPaths", "B", 3),
        "roomsinfo": ("Rooms", "B", 2), "arrow": ("Projectiles", "B", 4),
        "smsData_qq": ("OfflineGrants", "I", 2), "smsString_qq": ("OfflineLabels", "T", 2)
    }
    Stem = Path(Name).stem

    if Stem in Groups:
        Group, Field, Depth = Groups[Stem]
        Table = ResourceRows(Folder, Group, Data)
        Table.Array(Group, Field, Depth)
    elif re.fullmatch("mapmodule_[0-9]+", Stem):
        Table = ResourceRows(Folder, "MapRegions" + Stem.split("_")[1], Data)
        Table.Array("Tile", "S", 2)
    elif re.fullmatch("role_[0-9]+_act", Stem):
        Table = ResourceRows(Folder, "ActorFrames" + Stem.split("_")[1], Data)
        Table.Array("Frame", "S", 2)
        Table.Array("Parts", "S", 3)
        Table.Array("PoseBounds", "S", 2)
        Table.Array("AttackBounds", "S", 2)
        Table.Array("Animation", "S", 3)
    else:
        return Data

    return Table.Finish()

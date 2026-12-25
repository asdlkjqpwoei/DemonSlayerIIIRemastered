"""Build verification for the editable sources and the two binary string formats."""
from CompileConfig import BuildTables, CompileSettings
from ResourceCodec import ReadNumbers, ReadStrings, ResourceRows
from pathlib import Path
from tempfile import TemporaryDirectory
import csv
import shutil
import struct
import sys


def ExpectRejected(Operation, *Arguments):
    try:
        Operation(*Arguments)
    except (ValueError, KeyError, csv.Error):
        return

    raise AssertionError(f"{Operation.__name__} accepted invalid input")


def Write(File, Text):
    File.write_text(Text, encoding="utf-8", newline="\r\n")


def CheckLabels(Folder):
    Labels = Folder / "Sample.csv"
    Text = '剑, "A" ' + chr(0x1f3af)

    with Labels.open("w", encoding="utf-8-sig", newline="") as Stream:
        Writer = csv.writer(Stream)
        Writer.writerows([("Key", "Text"), ("NameText1", Text), ("NameText2", Text)])

    Source = b"\x00\x01X\x01\x00X"
    Table = ResourceRows(Folder, "Sample", Source)
    Table.Row("Name", "MT")
    Modified = Text[:-1].encode("utf-8") + b"\xed\xa0\xbc\xed\xbe\xaf"
    Wide = Text.encode("utf-16-be")
    Expected = struct.pack(">H", len(Modified)) + Modified + bytes([len(Wide) // 2]) + Wide

    if Table.Finish() != Expected:
        raise AssertionError("String lengths or character encoding changed")

    Write(Labels, "Key,Text\nTextOne,A\nTextOne,B\n")
    ExpectRejected(ReadStrings, Labels)
    Write(Labels, "Key,Text\nUnexpected,B\n")
    ExpectRejected(ResourceRows(Folder, "Sample", b"").Finish)


def CheckNumbers(Folder):
    Numbers = Folder / "Cells.yaml"
    Write(Numbers, "Row: [-128, 255, -32768, 2147483647, 1]\n")
    Source = bytes(9)
    Table = ResourceRows(Folder, "Cells", Source)
    Table.Row("Row", "BUSIF")

    if Table.Finish() != struct.pack(">bBhiB", -128, 255, -32768, 2147483647, 1):
        raise AssertionError("Numeric field order or width changed")

    for Text in ("Row: [1]\nRow: [2]\n", "Bad-Key: [1]\n", "Row: [1,]\n"):
        Write(Numbers, Text)
        ExpectRejected(ReadNumbers, Numbers)

    for Text in ("Row: [128]", "Row: [true]", "Row: [0, 1]"):
        Write(Numbers, Text + "\n")
        ExpectRejected(ResourceRows(Folder, "Cells", bytes(1)).Row, "Row", "B")

    Write(Numbers, "Row: [1]\n")
    ExpectRejected(ResourceRows(Folder, "Cells", bytes(1)).Row, "Row", "S")


def CheckSettings(Folder):
    Source = Path(__file__).resolve().parents[1] / "src"
    Output = Folder / "Generated"
    Output.mkdir()

    for Pattern in ("*.csv", "*.yaml"):
        for File in Source.glob(Pattern):
            shutil.copyfile(File, Folder / File.name)

    shutil.copytree(Source / "Rules", Folder / "Rules")
    Labels = Folder / "Resources" / "OfflineLabels.csv"
    Labels.parent.mkdir()
    shutil.copyfile(Source / "Resources" / Labels.name, Labels)

    BuildTables(Folder, Output)
    CompileSettings(Folder, Output)

    if len(sys.argv) > 1:
        Built = Path(sys.argv[1])

        for Name in ("Tables.cpp", "Tables.h", "Config.h"):
            if (Built / Name).read_bytes() != (Output / Name).read_bytes():
                raise AssertionError(f"Stale generated settings in {Name}")

    Probe = Folder / "Rules" / "ValidationProbe.yaml"
    Write(Probe, "ProbeAmount: [321, 1, 500]\n")
    CompileSettings(Folder, Output)

    if "ProbeAmount = 321;" not in (Output / "Config.h").read_text(encoding="utf-8"):
        raise AssertionError("Changed setting missing from header")

    Write(Labels, "Key,Text\nOfflineLabelsRow0Text2,{UnknownButton}\n")
    ExpectRejected(CompileSettings, Folder, Output)
    shutil.copyfile(Source / "Resources" / Labels.name, Labels)

    Write(Probe, "ProbeAmount: [501, 1, 500]\n")
    ExpectRejected(CompileSettings, Folder, Output)
    Write(Folder / "TableValues.yaml", "UnknownRow: [1]\n")
    ExpectRejected(BuildTables, Folder, Output)


def Main():
    with TemporaryDirectory(prefix="TableChecks-") as Work:
        Folder = Path(Work)
        CheckLabels(Folder)
        CheckNumbers(Folder)
        CheckSettings(Folder)

    print("PASS editable numeric rows, binary strings, settings and invalid input checks")


if __name__ == "__main__":
    Main()

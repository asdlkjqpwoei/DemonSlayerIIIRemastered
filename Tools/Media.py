"""Pack offline media only. Gameplay is implemented by the versioned C++ sources under Game/."""
import hashlib
import io
import os
from pathlib import Path
import struct
import sys
import zipfile
import zlib
import json
from ResourceCodec import CompileResource


def ValidateArtwork(Name, Native, Detail):
    Signature = b"\x89PNG\r\n\x1a\n"

    if len(Detail) < 33 or not Detail.startswith(Signature):
        raise ValueError(f"Artwork must replace a PNG image: {Name}")

    Width, Height = struct.unpack_from(">II", Native, 16 if Native.startswith(Signature) else 0)
    Size = struct.unpack_from(">II", Detail, 16)

    if not Width or not Height or Size not in ((2 * Width, 2 * Height), (4 * Width, 4 * Height)) or max(Size) > 4096:
        raise ValueError(f"{Name} must be exactly 2x or 4x {Width}x{Height}, up to 4096 per axis")

    Offset = len(Signature)
    HasPixels = False

    while Offset + 12 <= len(Detail):
        Length, Kind = struct.unpack_from(">I4s", Detail, Offset)
        End = Offset + 8 + Length

        if End + 4 > len(Detail) or zlib.crc32(Detail[Offset + 4:End]) != struct.unpack_from(">I", Detail, End)[0]:
            raise ValueError(f"Truncated or corrupt artwork: {Name}")

        if Offset == len(Signature) and (Kind != b"IHDR" or Length != 13):
            raise ValueError(f"Missing PNG header: {Name}")

        HasPixels |= Kind == b"IDAT" and Length > 0
        Offset = End + 4

        if Kind == b"IEND":
            if HasPixels and Length == 0 and Offset == len(Detail):
                return

            break

    raise ValueError(f"Incomplete artwork: {Name}")


def SaveMedia(Archive, Output):
    Data = bytearray()
    Folder = Path(__file__).resolve().parents[1] / "src/Resources"
    Entries = ["static const ResourceInfo Files[] = {"]

    ArtworkRoot = Folder.parent.parent / "Artwork"
    Artwork = {Image.relative_to(ArtworkRoot).as_posix(): Image for Image in ArtworkRoot.rglob("*.png")}

    for PathName in Archive.namelist():
        if PathName.endswith((".class", "/", ".txt", ".MF", "_mdo.mid")):
            continue

        # Only the studio splash belongs to the offline desktop game.
        if PathName.startswith("s60/") and PathName != "s60/01.png":
            continue

        Chunk = CompileResource(Folder, PathName, Archive.read(PathName))
        Name = json.dumps("/" + PathName, ensure_ascii=False)
        Fields = [len(Data), len(Chunk)]
        Data.extend(Chunk)

        if PathName.endswith(".png") or PathName.startswith(("data/role/", "data/scene/")) and PathName.endswith(".mid"):
            Key = Path(PathName).with_suffix(".png").as_posix()
            Image = Artwork.pop(Key, None)

            if Image:
                Detail = Image.read_bytes()
                ValidateArtwork(Key, Chunk, Detail)
                Fields.extend([len(Data), len(Detail)])
                Data.extend(Detail)

        Entries.append(f"    {{L{Name}, {', '.join(map(str, Fields))}}},")

    if Artwork:
        raise ValueError(f"Unknown image names in Artwork: {sorted(Artwork)}")

    Entries.append("};")
    (Output / "MediaIndex.h").write_text("\n".join(Entries) + "\n", encoding="utf-8", newline="\r\n")
    (Output / 'Media.bin').write_bytes(Data)
    Name = 'icon.png'
    Logo = Archive.read(Name)
    Width, Height = struct.unpack('>II', Logo[16:24])
    Icon = struct.pack('<HHHBBBBHHII', 0, 1, 1, Width, Height, 0, 0, 1, 32, len(Logo), 22)
    (Output / 'Game.ico').write_bytes(Icon + Logo)
    Resource = '101 RCDATA "Media.bin"\n102 ICON "Game.ico"\n'
    (Output / 'Media.rc').write_text(Resource, encoding='utf-8', newline='\r\n')


def Main():
    Root = Path(__file__).resolve().parents[1]
    Config = {}

    for Line in (Root / 'Tools/Game.yaml').read_text(encoding='utf-8').splitlines():
        Key, Value = Line.split(': ', 1)
        Config[Key] = Value

    Locations = [Root / 'Input', Root.parent.parent / 'Caches']

    if os.environ.get("MIDLET_DIR"):
        Locations.insert(0, Path(os.environ["MIDLET_DIR"]))

    Source = next((Folder / Config['File'] for Folder in Locations if (Folder / Config['File']).is_file()), None)

    if Source is None:
        raise FileNotFoundError('Set MIDLET_DIR to the directory containing ' + Config['File'])

    Data = Source.read_bytes()

    if hashlib.sha256(Data).hexdigest() != Config['SHA256']:
        raise ValueError('Unexpected source file, refusing to pack media')

    Output = Path(sys.argv[1])
    Output.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(io.BytesIO(Data)) as Archive:
        SaveMedia(Archive, Output)


if __name__ == '__main__':
    Main()

"""Independent barcode reader. Receives the exact PNG/JPEG bytes via stdin."""
import sys,io,json
from pathlib import Path
root=Path(__file__).resolve().parents[2]
sys.path[:0]=[str(root/'Windows/build/checklibs'),str(root/'Android/.tools/testlib')]
from PIL import Image
import zxingcpp
im=Image.open(io.BytesIO(sys.stdin.buffer.read()))
print(json.dumps([dict(text=b.text,position=str(b.position)) for b in zxingcpp.read_barcodes(im,formats=zxingcpp.BarcodeFormat.QRCode)]))

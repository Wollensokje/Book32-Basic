#!/usr/bin/env python3
"""Convert a PDF into a .cbz (zip of JPEG pages) for the Book32 eReader.

The reader shows "page books": a ZIP of baseline JPEG pages, sized for the
480x800 portrait screen at twice the resolution (960x1600), so the text stays
sharp when you zoom in with a long press on KEY3.

Usage:
    python3 pdf2cbz.py book.pdf                # writes book.cbz next to it
    python3 pdf2cbz.py book.pdf -o /Volumes/SD/book.cbz
    python3 pdf2cbz.py *.pdf --rotate-landscape

Needs Pillow plus ONE of these page renderers (first one found is used):
    pip install pypdfium2 pillow       (easiest, works on Windows/Mac/Linux)
    pdftoppm from Poppler               (brew install poppler / apt install poppler-utils)
    pip install pymupdf pillow
"""
import argparse
import io
import os
import shutil
import subprocess
import sys
import tempfile
import zipfile

from PIL import Image, ImageOps

BOX_W, BOX_H = 960, 1600  # twice the 480x800 screen


def render_pdfium(pdf_path):
    import pypdfium2 as pdfium
    doc = pdfium.PdfDocument(pdf_path)
    for i in range(len(doc)):
        page = doc[i]
        w, h = page.get_size()  # points
        scale = min(BOX_W / w, BOX_H / h) * 1.5  # render a bit larger, then downscale
        yield page.render(scale=scale).to_pil().convert("RGB")


def render_poppler(pdf_path):
    exe = shutil.which("pdftoppm")
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run([exe, "-r", "200", "-png", pdf_path, os.path.join(tmp, "p")], check=True)
        for name in sorted(os.listdir(tmp)):
            with Image.open(os.path.join(tmp, name)) as im:
                yield im.convert("RGB")


def render_mupdf(pdf_path):
    import fitz
    doc = fitz.open(pdf_path)
    for page in doc:
        r = page.rect
        zoom = min(BOX_W / r.width, BOX_H / r.height) * 1.5
        pix = page.get_pixmap(matrix=fitz.Matrix(zoom, zoom))
        yield Image.frombytes("RGB", (pix.width, pix.height), pix.samples)


def pick_renderer():
    try:
        import pypdfium2  # noqa: F401
        return render_pdfium
    except ImportError:
        pass
    if shutil.which("pdftoppm"):
        return render_poppler
    try:
        import fitz  # noqa: F401
        return render_mupdf
    except ImportError:
        pass
    sys.exit("No PDF renderer found. Run: pip install pypdfium2 pillow")


def convert(pdf_path, out_path, quality, rotate_landscape, grayscale):
    render = pick_renderer()
    count = 0
    with zipfile.ZipFile(out_path, "w", zipfile.ZIP_STORED) as cbz:  # JPEGs don't compress
        for image in render(pdf_path):
            if rotate_landscape and image.width > image.height:
                image = image.rotate(90, expand=True)
            image.thumbnail((BOX_W, BOX_H), Image.LANCZOS)
            if grayscale:
                image = ImageOps.autocontrast(image.convert("L"), cutoff=0.5)
            buf = io.BytesIO()
            # Baseline (not progressive) JPEG: that is what the reader decodes.
            image.save(buf, "JPEG", quality=quality, progressive=False, optimize=False)
            count += 1
            cbz.writestr(f"page_{count:04d}.jpg", buf.getvalue())
            print(f"\r{os.path.basename(pdf_path)}: page {count}", end="", flush=True)
    print(f"  ->  {out_path} ({os.path.getsize(out_path) / 1e6:.1f} MB)")
    return count


def main():
    ap = argparse.ArgumentParser(description="PDF -> CBZ for the Book32 eReader")
    ap.add_argument("pdf", nargs="+", help="PDF file(s)")
    ap.add_argument("-o", "--output", help="output .cbz (only with a single PDF)")
    ap.add_argument("-q", "--quality", type=int, default=82, help="JPEG quality (default 82)")
    ap.add_argument("--rotate-landscape", action="store_true",
                    help="turn landscape pages 90 degrees so they fill the portrait screen")
    ap.add_argument("--color", action="store_true", help="keep colour (default: grayscale)")
    args = ap.parse_args()
    if args.output and len(args.pdf) > 1:
        sys.exit("-o works with a single PDF")
    for pdf in args.pdf:
        out = args.output or os.path.splitext(pdf)[0] + ".cbz"
        convert(pdf, out, args.quality, args.rotate_landscape, not args.color)


if __name__ == "__main__":
    main()

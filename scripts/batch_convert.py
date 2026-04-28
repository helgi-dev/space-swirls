import os
import argparse
import struct
from PIL import Image

TRANSPARENT_COLOR = 0xF81F  # magenta - matches TRANSPARENT_COLOR in main_visuals.h

def convert_to_bin_file(input_path, output_path):
    try:
        img = Image.open(input_path).convert('RGBA')
    except FileNotFoundError:
        print(f"(ERROR) File {input_path} not found. Skipping.")
        return

    width, height = img.size

    with open(output_path, "wb") as f:
        for y in range(height):
            for x in range(width):
                r, g, b, a = img.getpixel((x, y))
                if a < 128:
                    rgb565 = TRANSPARENT_COLOR
                else:
                    r5 = (r >> 3) & 0x1F
                    g6 = (g >> 2) & 0x3F
                    b5 = (b >> 3) & 0x1F
                    rgb565 = (r5 << 11) | (g6 << 5) | b5
                    # avoid accidental collision with the magic color
                    if rgb565 == TRANSPARENT_COLOR:
                        rgb565 = (r5 << 11) | (min(g6 + 1, 0x3F) << 5) | b5

                f.write(struct.pack('<H', rgb565))

    print(f"(DEBUG) Saved: {output_path}")

def main():
    parser = argparse.ArgumentParser(description="Convert PNG sprites to raw RGB565 binary files.")
    parser.add_argument("folder", help="Path to folder with PNG files (0001.png ... 0036.png)")
    args = parser.parse_args()

    if not os.path.isdir(args.folder):
        print(f"(ERROR) Folder '{args.folder}' does not exist.")
        return

    # Input:  0001.png ... 0036.png  (as provided by teacher)
    # Output: 000.bin  ... 035.bin   (0-indexed, matches C loader)
    for i in range(1, 37):
        input_path  = os.path.join(args.folder, f"{i:04d}.png")
        output_path = os.path.join(args.folder, f"{i - 1:03d}.bin")
        convert_to_bin_file(input_path, output_path)

    print("(DEBUG) Done!")

if __name__ == "__main__":
    main()

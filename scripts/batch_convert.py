import os
import argparse
from PIL import Image

def convert_to_c_array_file(input_path, output_path, array_name):
    try:
        img = Image.open(input_path).convert('RGB')
    except FileNotFoundError:
        print(f"(ERROR) File {input_path} not found. Skipping.")
        return

    width, height = img.size

    with open(output_path, "w") as f:
        f.write(f"// Auto-generated sprite from {os.path.basename(input_path)}\n")
        f.write(f"uint16_t {array_name}[{height}][{width}] = {{\n")

        for y in range(height):
            f.write("    {")
            for x in range(width):
                r, g, b = img.getpixel((x, y))
                r5 = (r >> 3) & 0x1F
                g6 = (g >> 2) & 0x3F
                b5 = (b >> 3) & 0x1F
                rgb565 = (r5 << 11) | (g6 << 5) | b5
                f.write(f"0x{rgb565:04X}")
                if x < width - 1:
                    f.write(", ")
            f.write("},\n")
        f.write("};\n")
    print(f"(DEBUG) Saved: {output_path}")

def main():
    # Setup command line arguments
    parser = argparse.ArgumentParser(description="Convert 36 PNG sprite images to C arrays.")
    parser.add_argument("folder", help="Path to folder with PNG files")
    args = parser.parse_args()

    # Check if folder exists
    if not os.path.isdir(args.folder):
        print(f"(ERROR) Folder '{args.folder}' does not exist.")
        return

    # Process files
    for i in range(1, 37):
        input_filename = f"{i:04d}.png"
        input_path = os.path.join(args.folder, input_filename)
        
        angle = (i - 1) * 10
        output_filename = f"{angle:03d}.txt"
        output_path = os.path.join(args.folder, output_filename)
        
        array_name = f"sprite_{angle:03d}"

        convert_to_c_array_file(input_path, output_path, array_name)

    print("(DEBUG) Done! All files processed successfully.")

if __name__ == "__main__":
    main()
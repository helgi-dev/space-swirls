import os
import argparse
import glob
from PIL import Image


TRANSPARENT_COLOR = 0xF81F  # magenta - matches TRANSPARENT_COLOR in main_visuals.h

def generate_c_array(folder_path):
    folder_name = os.path.basename(os.path.normpath(folder_path))
    array_name = folder_name.replace('-', '_').replace(' ', '_')

    png_files = sorted(glob.glob(os.path.join(folder_path, "*.png")))
    
    if not png_files:
        print(f"(ERROR) No PNG files found in {folder_path}")
        return

    c_file_path = os.path.join(folder_path, f"{array_name}.c")
    h_file_path = os.path.join(folder_path, f"{array_name}.h")

    total_pixels = 0
    frame_count = len(png_files)

    with open(c_file_path, "w") as f_c:
        f_c.write(f'#include "{array_name}.h"\n\n')
        f_c.write(f"const uint16_t {array_name}_array[] = {{\n")

        for png_file in png_files:
            try:
                img = Image.open(png_file).convert('RGBA')
            except Exception as e:
                print(f"(ERROR) Failed to process {png_file}: {e}")
                continue
                
            width, height = img.size
            for y in range(height):
                for x in range(width):
                    r, g, b, a = img.getpixel((x, y))
                    if a < 128:
                        # (CHANGE) Added 4-way neighborhood check for thin black outline
                        is_outline = False
                        for dx, dy in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
                            nx, ny = x + dx, y + dy
                            if 0 <= nx < width and 0 <= ny < height:
                                if img.getpixel((nx, ny))[3] >= 128:
                                    is_outline = True
                                    break
                                    
                        if is_outline:
                            rgb565 = 0x0000
                        else:
                            rgb565 = TRANSPARENT_COLOR
                    else:
                        r5 = (r >> 3) & 0x1F
                        g6 = (g >> 2) & 0x3F
                        b5 = (b >> 3) & 0x1F
                        rgb565 = (r5 << 11) | (g6 << 5) | b5
                        if rgb565 == TRANSPARENT_COLOR:
                            rgb565 = (r5 << 11) | (min(g6 + 1, 0x3F) << 5) | b5

                    f_c.write(f"0x{rgb565:04X}, ")
                    total_pixels += 1
            f_c.write("\n")

        f_c.write("};\n\n")
        f_c.write(f"const unsigned int {array_name}_len = {total_pixels};\n")
        f_c.write(f"const unsigned int {array_name}_frame_count = {frame_count};\n")

    with open(h_file_path, "w") as f_h:
        header_guard = f"{array_name.upper()}_H"
        f_h.write(f"#ifndef {header_guard}\n")
        f_h.write(f"#define {header_guard}\n\n")
        f_h.write("#include <stdint.h>\n\n")
        f_h.write(f"extern const uint16_t {array_name}_array[];\n")
        f_h.write(f"extern const unsigned int {array_name}_len;\n")
        f_h.write(f"extern const unsigned int {array_name}_frame_count;\n\n")
        f_h.write(f"#endif // {header_guard}\n")

    print(f"(DEBUG) Successfully generated: {c_file_path} and {h_file_path}")

def main():
    parser = argparse.ArgumentParser(description="Convert PNG sprites directly to C arrays (RGB565).")
    parser.add_argument("folder", help="Path to folder with PNG files")
    args = parser.parse_args()

    if not os.path.isdir(args.folder):
        print(f"(ERROR) Folder '{args.folder}' does not exist.")
        return

    generate_c_array(args.folder)

if __name__ == "__main__":
    main()
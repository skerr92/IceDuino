import sys

def bin_to_header(bin_file, header_file, array_name):
    with open(bin_file, "rb") as f:
        data = f.read()

    with open(header_file, "w") as f:
        f.write(f"#ifndef {array_name.upper()}_H\n")
        f.write(f"#define {array_name.upper()}_H\n\n")
        f.write(f"const unsigned char {array_name}[] = {{\n    ")
        for i, byte in enumerate(data):
            f.write(f"0x{byte:02X}")
            if i != len(data) - 1:
                f.write(", ")
            if (i + 1) % 12 == 0:
                f.write("\n    ")
        f.write("\n};\n\n")
        f.write(f"const unsigned int {array_name}_len = {len(data)};\n\n")
        f.write(f"#endif // {array_name.upper()}_H\n")

if __name__ == "__main__":
    if len(sys.argv) != 4:
        print(f"Usage: {sys.argv[0]} <input.bin> <output.h> <array_name>")
        sys.exit(1)

    bin_to_header(sys.argv[1], sys.argv[2], sys.argv[3])

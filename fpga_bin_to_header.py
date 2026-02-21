import sys

# Usage: python fpga_bin_to_header.py <input_binary_file> <output_header_file> <array_name>

def bin_to_c_header(bin_file, header_file, array_name):
    with open(bin_file, 'rb') as f:
        data = f.read()

    with open(header_file, 'w') as f:
        f.write(f"// Auto-generated C header from {bin_file}\n")
        f.write(f"// Array name: {array_name}\n\n")
        f.write(f"#ifndef {array_name.upper()}_H\n")
        f.write(f"#define {array_name.upper()}_H\n\n")
        f.write(f"const unsigned char {array_name}[] = {{\n")

        line = []
        for i, byte in enumerate(data):
            line.append(f"0x{byte:02X}")
            if (i + 1) % 12 == 0:
                f.write('  ' + ', '.join(line) + ',\n')
                line = []
        if line:
            f.write('  ' + ', '.join(line) + '\n')

        f.write(f"}};\n\n")
        f.write(f"const unsigned int {array_name}_len = {len(data)};\n\n")
        f.write(f"#endif // {array_name.upper()}_H\n")


if __name__ == '__main__':
    if len(sys.argv) != 4:
        print('Usage: python fpga_bin_to_header.py <input_binary_file> <output_header_file> <array_name>')
        sys.exit(1)

    bin_to_c_header(sys.argv[1], sys.argv[2], sys.argv[3])

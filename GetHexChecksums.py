import zlib
import os

def compute_crc32(file_path):
    with open(file_path, 'rb') as file:
        crc_value = 0
        while True:
            chunk = file.read(1024)
            if not chunk:
                break
            crc_value = zlib.crc32(chunk, crc_value)
        return crc_value & 0xFFFFFFFF

def main():
    files = [
        # Add your file paths here
        'Build/P0337-00.hex',
        'Build/P0337-10.hex',
        'Build/P0337-20.hex',
        'Build/P0337-30.hex',
        'Build/P0337-40.hex',
        'Build/P0337-50.hex',
        'Build/P0337-60.hex',
        'Build/P0337-70.hex',
    ]

    for file_path in files:
        if os.path.isfile(file_path):
            crc32_value = compute_crc32(file_path)
            print(f"CRC32 of {file_path}: {hex(crc32_value)}")
        else:
            print(f"{file_path} does not exist or is not a file.")

if __name__ == "__main__":
    main()

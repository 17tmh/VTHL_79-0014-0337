import argparse
import serial
from hs2_lib import ObjDir_ReadByte, ObjDir_ReadWord, port_helptext


def get_args():
    parser = argparse.ArgumentParser()
    parser.add_argument("port", help=port_helptext)
    return parser.parse_args()


def main():
    args = get_args()
    myser = serial.Serial(args.port, 9600, timeout=0.1)

    print(f"Flag0   = {ObjDir_ReadByte(myser, 0x07)}")
    print(f"Status0 = {ObjDir_ReadByte(myser, 0x08)}")
    print(f"Status1 = {ObjDir_ReadByte(myser, 0x09)}")
    print("")
    print(f"POS1 = {ObjDir_ReadWord(myser, 0x10)}")
    print(f"POS2 = {ObjDir_ReadWord(myser, 0x12)}")
    print(f"POS5 = {ObjDir_ReadWord(myser, 0x14)}")
    print(f"POS6 = {ObjDir_ReadWord(myser, 0x16)}")

    myser.close()


if __name__ == "__main__":
    main()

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

    print(f"ubParm_CMD0        = {ObjDir_ReadByte(myser, 0x00)}")
    print(f"ubParm_res01       = {ObjDir_ReadByte(myser, 0x01)}")
    print(f"ubParm_PARM0       = {ObjDir_ReadByte(myser, 0x02)}")
    print(f"ubParm_res03       = {ObjDir_ReadByte(myser, 0x03)}")
    print(f"ubParm_res04       = {ObjDir_ReadByte(myser, 0x04)}")
    print(f"ubParm_SPC_DAT     = {ObjDir_ReadByte(myser, 0x05)}")
    print(f"ubParm_MODE        = {ObjDir_ReadByte(myser, 0x06)}")
    print(f"ubParm_FLAG0       = {ObjDir_ReadByte(myser, 0x07)}")
    print(f"ubParm_STATUS0     = {ObjDir_ReadByte(myser, 0x08)}")
    print(f"ubParm_STATUS1     = {ObjDir_ReadByte(myser, 0x09)}")
    print(f"uwParm_RAMPOS      = {ObjDir_ReadWord(myser, 0x0A)}")
    print(f"ubParm_DIN0        = {ObjDir_ReadByte(myser, 0x0C)}")
    print(f"ubParm_UTREACHED   = {ObjDir_ReadByte(myser, 0x0D)}")
    print(f"ubParm_DOUT0       = {ObjDir_ReadByte(myser, 0x0E)}")
    print(f"ubParm_BOOSTREQ    = {ObjDir_ReadByte(myser, 0x0F)}")
    print(f"uwParm_POS1        = {ObjDir_ReadWord(myser, 0x10)}")
    print(f"uwParm_POS2        = {ObjDir_ReadWord(myser, 0x12)}")
    print(f"uwParm_POS5        = {ObjDir_ReadWord(myser, 0x14)}")
    print(f"uwParm_POS6        = {ObjDir_ReadByte(myser, 0x16)}")
    print(f"ubParm_TIME2       = {ObjDir_ReadByte(myser, 0x18)}")
    print(f"ubParm_PARM_BOOST  = {ObjDir_ReadByte(myser, 0x19)}")
    print(f"ubParm_PARM_OT1    = {ObjDir_ReadByte(myser, 0x1A)}")
    print(f"ubParm_PARM_UT1    = {ObjDir_ReadByte(myser, 0x1B)}")
    print(f"ubParm_PARM_OT2    = {ObjDir_ReadByte(myser, 0x1C)}")
    print(f"ubParm_PARM_UT2    = {ObjDir_ReadByte(myser, 0x1D)}")
    print(f"uwParm_POS_OT      = {ObjDir_ReadWord(myser, 0x1E)}")

    myser.close()


if __name__ == "__main__":
    main()

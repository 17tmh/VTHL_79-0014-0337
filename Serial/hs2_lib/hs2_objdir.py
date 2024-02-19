import argparse
import serial
from .common import port_helptext


class Hs2_Error_Exception(Exception):
    pass


class Hs2_Busy_Exception(Exception):
    pass


class Hs2_DataIntegrityError_Exception(Exception):
    pass


def MakePretty(someBytes):
    result = "|"
    for byte in someBytes:
        result += " {:02x}".format(byte) + " |"
    return result


def GetChk(ba):
    assert len(ba) >= 3
    return ba[0] ^ ba[1] ^ ba[2]  # XOR


def ObjDirAccess(ser, req, adr, dat):
    send = bytearray([req, adr, dat])
    send.append(GetChk(send))
    ser.write(send)
    receive = bytearray(ser.read(4))
    VerifyReceivedData(receive)
    return send, receive


def VerifyReceivedData(receive):
    if len(receive) < 4:
        raise ConnectionError("Did not receive 4 bytes.")
    if len(receive) == 4:
        if receive[3] != GetChk(receive):
            raise Hs2_DataIntegrityError_Exception("Received wrong CHK byte.")
        if not IsValidAck(receive[0]):
            raise Hs2_DataIntegrityError_Exception("Received invalid ACK byte.")
        if receive[0] == ACK_ERROR:
            raise Hs2_Error_Exception
        if receive[0] == ACK_BUSY:
            raise Hs2_Busy_Exception


def IsValidAck(ack):
    if ack == ACK_READ_OK:
        return True
    if ack == ACK_WRITE_OK:
        return True
    if ack == ACK_ERROR:
        return True
    if ack == ACK_BUSY:
        return True
    return False


def ValueIsUint8(v):
    return v >= 0x00 and v <= 0xFF


def ValueIsUint16(v):
    return v >= 0x0000 and v <= 0xFFFF


def ObjDir_ReadByte(ser, adr):
    assert ValueIsUint8(adr)
    _, receive = ObjDirAccess(ser, REQ_READ, adr, 0x00)
    assert receive[0] == ACK_READ_OK
    return receive[2]


def ObjDir_ReadWord(ser, adr):
    assert ValueIsUint16(adr)
    lowByte = ObjDir_ReadByte(ser, adr)
    highByte = ObjDir_ReadByte(ser, adr + 1)
    return (highByte << 8) | lowByte


def ObjDir_WriteByte(ser, adr, dat):
    assert ValueIsUint8(adr)
    assert ValueIsUint8(dat)
    _, receive = ObjDirAccess(ser, REQ_WRITE, adr, dat)
    assert receive[0] == ACK_WRITE_OK
    return


def ObjDir_WriteWord(ser, adr, dat):
    assert ValueIsUint8(adr)
    assert ValueIsUint16(dat)
    lowByte = dat & 0xFF
    highByte = (dat & 0xFF00) >> 8
    ObjDir_WriteByte(ser, adr, lowByte)
    ObjDir_WriteByte(ser, adr + 1, highByte)
    return


HS2_ADR_MAX = 0x1F

REQ_READ = 0x40
REQ_WRITE = 0x2F

ACK_READ_OK = 0x4F
ACK_WRITE_OK = 0x60
ACK_ERROR = 0x80
ACK_BUSY = 0xFF


def get_args():
    parser = argparse.ArgumentParser()
    parser.add_argument("port", help=port_helptext)
    return parser.parse_args()


def read_entire_objdir(port):
    myser = serial.Serial(port, 9600, timeout=0.1)

    REQ = REQ_READ
    DAT = 0x00

    for ADR in range(HS2_ADR_MAX + 1):
        s, r = ObjDirAccess(myser, REQ, ADR, DAT)
        print("Send      (hex): " + MakePretty(s))
        print("Receive   (hex): " + MakePretty(r))
        print("")

    myser.close()


def main():
    args = get_args()
    read_entire_objdir(args.port)


if __name__ == "__main__":
    main()

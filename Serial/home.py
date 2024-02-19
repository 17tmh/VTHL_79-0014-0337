import argparse
import serial
import time
import matplotlib.pyplot as plt
from hs2_lib import port_helptext, ObjDir_WriteByte, ObjDir_ReadByte, ObjDir_ReadWord
import numpy as np


def get_args():
    parser = argparse.ArgumentParser()
    parser.add_argument("port", help=port_helptext)
    return parser.parse_args()


def plot(values):
    fig, axs = plt.subplots()
    axs.plot(values)
    axs.set_ylabel("analog input")
    axs.grid(True)
    axs.invert_yaxis()
    plt.show()


def get_adc_samples(port, num):
    myser = serial.Serial(port, 9600, timeout=0.1)
    AinValues = np.zeros(num)
    for i in range(num):
        try:
            Ain = ObjDir_ReadWord(myser, 0x0A)
            AinValues[i] = Ain
            print(f"Ain[{i}] = {Ain}")
        except ConnectionError:
            print(f"{i}: ConnectionError")
        except Exception:
            pass
    myser.close()
    return AinValues


def main():
    args = get_args()

    myser = serial.Serial(args.port, 9600, timeout=0.1)
    ObjDir_WriteByte(myser, 0x00, 0x01)
    print(f"Flag0 = {ObjDir_ReadByte(myser, 0x07)}")
    myser.close()

    plot(get_adc_samples(args.port, 100))

    myser = serial.Serial(args.port, 9600, timeout=0.1)
    print(f"Flag0 = {ObjDir_ReadByte(myser, 0x07)}")
    myser.close()

    # for i in range(20):
    #     print(f"Flag0 = {ObjDir_ReadByte(myser, 0x07)}")
    #     print(f"   ACD = {ObjDir_ReadWord(myser, 0x0A)}")
    #     time.sleep(0.1)


if __name__ == "__main__":
    main()

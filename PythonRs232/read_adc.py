import argparse
import serial
import matplotlib.pyplot as plt
import numpy as np
from hs2_lib import ObjDir_ReadWord, port_helptext


def get_args():
    parser = argparse.ArgumentParser()
    parser.add_argument("port", help=port_helptext)
    parser.add_argument(
        "-s",
        "--samples",
        default=100,
        type=int,
        help="Number of ADC samples (default: 100)",
    )
    parser.add_argument(
        "-p", "--plot", action="store_true", help="plot analog input values"
    )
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
            Ain = ObjDir_ReadWord(
                myser, 0x0A
            )  # 0A: Aktuelle Stößelposition (=AIN0 gefiltert)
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
    samples = get_adc_samples(args.port, args.samples)
    if args.plot is True:
        plot(samples)


if __name__ == "__main__":
    main()

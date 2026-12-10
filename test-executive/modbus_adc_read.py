from pymodbus.client import ModbusSerialClient
import csv
from datetime import datetime

uut_serial = input("Enter UUT Serial Number: ")
testCondition = input("Enter Test Condition(NOMINAL, UNDERVOLTAGE, OVERVOLTAGE): ")
timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

print("UUT Serial Number: ", uut_serial)
print("Time stamp: ", timestamp)
client = ModbusSerialClient(
    port = 'COM14',
    baudrate = 9600,
    bytesize = 8,
    parity = 'E',
    stopbits = 1,
    timeout= 1
)

client.connect()

response = client.read_holding_registers(address=0, count = 3, device_id=1)

if response.isError():
    print("ERROR")
else:
    print("CONNECTION SUCCESS")
    firmware = response.registers[0]
    adcCount = response.registers[1]
    milVolts = response.registers[2]

    volts = milVolts / 1000

    print(firmware)
    print("Raw ADC Count: ", adcCount)
    print("Millivolts: ", milVolts)
    print("Volts: ", round(volts, 3), "V")

    lowerVolt = 1.2
    upperVolt = 1.3

    firmwareTest = firmware == 100
    voltTest = lowerVolt <= volts <= upperVolt

    print("Firmware Test: ", "PASS" if firmwareTest else "FAIL")
    print("Voltage Test: ", "PASS" if voltTest else "FAIL")

    overallTest = firmwareTest and voltTest

    with open("../results/functional_test_results.csv", "a", newline="") as file:
        writer = csv.writer(file)
        if file.tell() == 0:
            writer.writerow(["Serial Number", "Timestamp", "Firmware", "ADC Count", "Millivolts", "Volts", "Lower Volt", "Upper Volt", "Firmware Test", "Voltage Test", "Overall Test", "Test Condition"])
            
        writer.writerow([uut_serial, timestamp, firmware, adcCount, milVolts, round(volts, 3), lowerVolt, upperVolt, "PASS" if firmwareTest else "FAIL", "PASS" if voltTest else "FAIL", "PASS" if overallTest else "FAIL", testCondition])

    if overallTest:
        print("Overall Test: PASS")
    else:
        print("Overall Test: FAIL")


client.close()
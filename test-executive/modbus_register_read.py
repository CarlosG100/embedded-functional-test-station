from pymodbus.client import ModbusSerialClient

client = ModbusSerialClient(
    port = 'COM14',
    baudrate = 9600,
    bytesize = 8,
    parity = 'E',
    stopbits = 1,
    timeout = 1
)

client.connect()

response = client.read_holding_registers(address=0, count=1, device_id=1)

if response.isError():
    print("communication error")
    print(response)
else:

    print(response.registers[0])
    test_pass = response.registers[0] == 100

    if test_pass:
        print("Test passed")
    else:
        print("Test failed")



client.close()
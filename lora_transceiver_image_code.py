import time
import serial
import pickle
from picamera2 import Picamera2

baud_transmission_rate = 115200
port_name = '/dev/ttyS0'

serial_port = serial.Serial(port_name, baud_transmission_rate, timeout=1)

raspberrypi_camera = Picamera2()
raspberrypi_camera.preview_configuration.main.size = (70, 70)
raspberrypi_camera.preview_configuration.main.format = 'RGB888'
raspberrypi_camera.preview_configuration.align()
raspberrypi_camera.configure('preview')

while True:

    RGB_conversion = 0

    raspberrypi_camera.start()
    image_camera_frame = raspberrypi_camera.capture_array()
    raspberrypi_camera.stop()

    image_serialization = pickle.dumps(image_camera_frame)
    image_deserialization = pickle.loads(image_serialization)

    image_deserialization_length = len(image_deserialization)

    for deserialized_val in range(image_deserialization_length):
        RGB_conversion += image_deserialization[deserialized_val]
        deserialized_val += 1

    RGB_vals_length = len(RGB_conversion)

    for RGB_val in range(RGB_vals_length):
        single_RGB_val = RGB_conversion[RGB_val]
        string_RGB_val = str(single_RGB_val)
        serial_port.write('AT+SEND=8,13,' + string_RGB_val.encode() + ',\r\n')
        time.sleep(1.5)
        RGB_val += 1

    serial_port.write('AT+SEND=8,15,construct_image\r\n')
    time.sleep(1.5)



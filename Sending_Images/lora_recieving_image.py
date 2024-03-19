from PIL import Image
import serial

baud_transmission_rate = 115200
port_name = '/dev/ttyS0'

serial_port = serial.Serial(port_name, baud_transmission_rate, timeout=1)

minimum_segments = 3
single_pixel = 0

def convert_to_greyscale(color_red, color_green, color_blue):
    green_conversion = 0.62 * color_green
    blue_conversion = 0.10 * color_blue
    red_conversion = 0.28 * color_red

    image_greyscale_conversion = green_conversion + blue_conversion + red_conversion

    image_greyscale_conversion = int(image_greyscale_conversion)

    return image_greyscale_conversion

while True:
    rgb_vals_recieved = []

    if serial_port.read(200):
        data_recieved = serial_port.read(200)
        data_recieved_decoded = data_recieved.decode('utf-8')
        segments_splitted = data_recieved_decoded.split(',')
        

        segment_length = len(segments_splitted)

        if segment_length >= minimum_segments:
            rgb_data = segments_splitted[2]
            rgb_data_split = rgb_data.strip()

            if rgb_data_split == 'construct_image':
                rgb_vals_recieved_length = len(rgb_vals_recieved)
                height_of_image = rgb_vals_recieved_length ** (1/4)
                width_of_image = rgb_vals_recieved_length ** (1/4)

                image_construction = Image.new("New Image", (int(width_of_image), int(height_of_image)))

                for image_row in range(0, int(height_of_image)):
                    for image_column in range(0, int(width_of_image)):
                        if single_pixel != rgb_vals_recieved_length:
                            red_color, green_color, blue_color = rgb_vals_recieved[single_pixel]
                            image_greyscaled = convert_to_greyscale(red_color, green_color, blue_color)
                            image_construction.putpixel((image_column, image_row), image_greyscaled)

                        single_pixel = (image_row * width_of_image) + image_column

                image_construction.show()
                break

            if rgb_data_split.startswith('['):
                if rgb_data_split.endswith(']'):
                    single_rgb_val = rgb_data_split[1:-1].split()
                    mapped_rgb_val = map(int, single_rgb_val)
                    rgb_val_tuple_conversion = tuple(mapped_rgb_val)
                    rgb_vals_recieved.append(rgb_val_tuple_conversion)
                        


from sklearn.model_selection import train_test_split
import pandas as pd
import serial
from sklearn.linear_model import LogisticRegression
import numpy as np

def predict_landmine_or_not_function(voltage_val):
    predict_landmine_or_not = model.predict(voltage_val)

    predict_landmine_or_not = str(predict_landmine_or_not)

    if predict_landmine_or_not == '[1]':
        print('A landmine has not been detected')

    elif predict_landmine_or_not == '[2]':
        print('A landmine has been detected')



baud_transmission_rate = 9600
port_name = '/dev/cu.usbmodem11101'

serial_port = serial.Serial(port_name, baud_transmission_rate)

df = pd.read_csv("dataset_voltage_type_1.csv")

X_train, X_test, y_train, y_test = train_test_split(df[['V']], df.M, test_size = 0.2)

model = LogisticRegression()

model.fit(X_train, y_train)

while True:
    voltage_readings = serial_port.readline()
    converted_voltage_readings = str(voltage_readings, 'UTF-8')
    
    voltage_reading_np = np.array(int(converted_voltage_readings))
    reshaped_voltage_value = voltage_reading_np.reshape(1, -1)

    predict_landmine_or_not_function(reshaped_voltage_value)

import wave
import csv
import struct
import datetime
import tkinter as tk
from tkinter import filedialog, messagebox
import pandas as pd


SIZE_BUFFER_AUDIO = 192
SIZE_BUFFER_TIME = 4
SIZE_BUFFER_SENSOR = 20

SIZE_BUFFER_ALL = SIZE_BUFFER_AUDIO + SIZE_BUFFER_TIME + SIZE_BUFFER_SENSOR

def extract_data_from_raw_file(file_path):
    with open(file_path, 'rb') as file:
        raw_data = file.read()
        
    time_data = []
    sensor_data = []
    
    audio_data = []
    for i in range(0, len(raw_data), SIZE_BUFFER_ALL):
        audio_chunk = raw_data[i:i+SIZE_BUFFER_AUDIO]
        audio_data.append(audio_chunk)
        
        time_chunk = raw_data[i+SIZE_BUFFER_AUDIO:i+SIZE_BUFFER_AUDIO+SIZE_BUFFER_TIME]
        sensor_chunk = raw_data[i+SIZE_BUFFER_AUDIO+SIZE_BUFFER_TIME:i+SIZE_BUFFER_ALL]
        
        time_data.append(time_chunk)
        sensor_data.append(sensor_chunk)
        
    return audio_data, time_data, sensor_data


def save_audio_to_wav(audio_data, output_file):
    wav_file = wave.open(output_file, 'wb')
    wav_file.setnchannels(1)  
    wav_file.setsampwidth(2)  
    wav_file.setframerate(48000)  
    wav_file.writeframes(b''.join(audio_data))
    wav_file.close()


def save_data_to_csv(time_data, sensor_data, output_file):
    with open(output_file, 'w', newline='') as file:
        writer = csv.writer(file, delimiter=',')
        writer.writerow(['Time(ms)', 'PPG', 'ECG', 'Gauge', 'Thermistor', 'Xaccel', 'Yaccel', 'Zaccel'])
        for time, sensors in zip(time_data, sensor_data):
            time_value = int.from_bytes(time, byteorder='little', signed=False) 
            row = [(time_value)]
            for i in range(0, len(sensors), SIZE_BUFFER_SENSOR):
                ppg_value = struct.unpack('h',sensors[i:i+2])[0]
                ecg_value = struct.unpack('h',sensors[i+2:i+4])[0]
                gauge_value = struct.unpack('h',sensors[i+4:i+6])[0]
                thermistor_value = struct.unpack('h',sensors[i+6:i+8])[0]
                xaccel_value = struct.unpack('f',sensors[i+8:i+12])[0]
                yaccel_value = struct.unpack('f',sensors[i+12:i+16])[0]
                zaccel_value = struct.unpack('f',sensors[i+16:i+20])[0]
                
                row.append((ppg_value))
                row.append((ecg_value))
                row.append((gauge_value))
                row.append((thermistor_value))
                row.append((xaccel_value))
                row.append((yaccel_value))
                row.append((zaccel_value))
            
            writer.writerow(row)


root = tk.Tk()
root.withdraw()

messagebox.showinfo("Information", "Please select the RAW file to extract audio and sensors data.")
file_path = filedialog.askopenfilename()
audio_data, time_data, sensor_data = extract_data_from_raw_file(file_path)

messagebox.showinfo("Information", "Please select the folder to save the files.")
output_folder = filedialog.askdirectory()

current_datetime = datetime.datetime.now()
datetime_string = current_datetime.strftime("%d-%m-%Y___%Hh%M")


output_wav_file = f"{output_folder}/B3_AUDIO_{datetime_string}.wav"
save_audio_to_wav(audio_data, output_wav_file)

output_csv_file = f"{output_folder}/B3_DATA_SENSORS_{datetime_string}.csv"
save_data_to_csv(time_data, sensor_data, output_csv_file)








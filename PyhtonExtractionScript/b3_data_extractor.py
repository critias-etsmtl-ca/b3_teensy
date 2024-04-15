import wave
import csv
import struct
import datetime
import tkinter as tk
from tkinter import filedialog, messagebox, simpledialog
import pandas as pd

SIZE_BUFFER_AUDIO = 48 * 2 * 2 * 2  # size of buffer, number of time buffered, sizeof int16
SIZE_BUFFER_TIME = 4
SIZE_BUFFER_SENSOR = 44

SIZE_BUFFER_ALL = SIZE_BUFFER_AUDIO + SIZE_BUFFER_TIME + SIZE_BUFFER_SENSOR

# Demande à l'utilisateur d'entrer un nom pour le périphérique
device_name = simpledialog.askstring("Device Name", "Please enter a name for the device:")

# Fonction pour extraire les données audio, de temps et de capteurs à partir du fichier brut
def extract_data_from_raw_file(file_path):
    with open(file_path, 'rb') as file:
        raw_data = file.read()

    time_data = []
    sensor_data = []
    audio_data = []
    
    # Add an integrity check to see if the data is not corrupted or has done weird things (verify divisibility by Suize buffer)

    # Parcours le fichier brut en chunks de taille appropriée pour extraire les données
    for i in range(0, len(raw_data), SIZE_BUFFER_ALL):
        audio_chunk = raw_data[i:i+SIZE_BUFFER_AUDIO]
        audio_data.append(audio_chunk)

        time_chunk = raw_data[i+SIZE_BUFFER_AUDIO:i+SIZE_BUFFER_AUDIO+SIZE_BUFFER_TIME]
        sensor_chunk = raw_data[i+SIZE_BUFFER_AUDIO+SIZE_BUFFER_TIME:i+SIZE_BUFFER_ALL]

        time_data.append(time_chunk)
        sensor_data.append(sensor_chunk)

    return audio_data, time_data, sensor_data

# Fonction pour enregistrer les données audio dans un fichier WAV
def save_audio_to_wav(audio_data, output_file):
    wav_file = wave.open(output_file, 'wb')
    wav_file.setnchannels(1)  
    wav_file.setsampwidth(2)  
    wav_file.setframerate(48000)  
    wav_file.writeframes(b''.join(audio_data))
    wav_file.close()

# Fonction pour enregistrer les données de capteurs dans un fichier CSV
def save_data_to_csv(time_data, sensor_data, output_file):
    with open(output_file, 'w', newline='') as file:
        writer = csv.writer(file, delimiter=',')
        # Écrit l'en-tête du fichier CSV avec les noms des colonnes
        writer.writerow([device_name + ' Time(ms)',
                         device_name + ' PPG',
                         device_name + ' ECG',
                         device_name + ' Gauge',
                         device_name + ' Thermistor',
                         device_name + ' Xaccel',
                         device_name + ' Yaccel',
                         device_name + ' Zaccel',
                         device_name + ' Xgyro',
                         device_name + ' Ygyro',
                         device_name + ' Zgyro',
                         device_name + ' Xmag',
                         device_name + ' Ymag',
                         device_name + ' Zmag'])
        # Parcours les données de temps et de capteurs pour les enregistrer dans le fichier CSV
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
                xgyro_value = struct.unpack('f',sensors[i+20:i+24])[0]
                ygyro_value = struct.unpack('f',sensors[i+24:i+28])[0]
                zgyro_value = struct.unpack('f',sensors[i+28:i+32])[0]
                xmag_value = struct.unpack('f',sensors[i+32:i+36])[0]
                ymag_value = struct.unpack('f',sensors[i+36:i+40])[0]
                zmag_value = struct.unpack('f',sensors[i+40:i+44])[0]
                
                row.append((ppg_value))
                row.append((ecg_value))
                row.append((gauge_value))
                row.append((thermistor_value))
                row.append((xaccel_value))
                row.append((yaccel_value))
                row.append((zaccel_value))
                row.append((xgyro_value))
                row.append((ygyro_value))
                row.append((zgyro_value))
                row.append((xmag_value))
                row.append((ymag_value))
                row.append((zmag_value))
            
            writer.writerow(row)

# Crée une fenêtre de dialogue tkinter pour demander à l'utilisateur de sélectionner le fichier brut
root = tk.Tk()
root.withdraw()

messagebox.showinfo("Information", "Please select the RAW file to extract audio and sensors data.")
file_path = filedialog.askopenfilename()
audio_data, time_data, sensor_data = extract_data_from_raw_file(file_path)

# Demande à l'utilisateur de sélectionner le dossier de destination pour enregistrer les fichiers WAV et CSV
messagebox.showinfo("Information", "Please select the folder to save the files.")
output_folder = filedialog.askdirectory()

# Obtenir la date et l'heure actuelles pour inclure dans le nom des fichiers de sortie
current_datetime = datetime.datetime.now()
datetime_string = current_datetime.strftime("%d-%m-%Y___%Hh%M")

# Définit les noms de fichiers de sortie pour le fichier WAV et le fichier CSV
output_wav_file = f"{output_folder}/{device_name}_AUDIO_{datetime_string}.wav"
output_csv_file = f"{output_folder}/{device_name}_DATA_SENSORS_{datetime_string}.csv"

# Enregistre les données audio dans un fichier WAV
save_audio_to_wav(audio_data, output_wav_file)

# Enregistre les données de capteurs dans un fichier CSV
save_data_to_csv(time_data, sensor_data, output_csv_file)

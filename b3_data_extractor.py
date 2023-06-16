import wave
import csv
import struct

SIZE_BUFFER_AUDIO = 192
SIZE_BUFFER_TIME = 4
SIZE_BUFFER_SENSOR = 14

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
        writer = csv.writer(file)
        writer.writerow(['Time(ms)', 'PPG', 'ECG', 'Gauge', 'Thermistor', 'Xaccel', 'Yaccel', 'Zaccel'])
        for time, sensors in zip(time_data, sensor_data):
            time_value = int.from_bytes(time, byteorder='little', signed=False) 
            row = [float(time_value)]
            for i in range(0, len(sensors), SIZE_BUFFER_SENSOR):
                ppg_value = struct.unpack('h',sensors[i:i+2])[0]
                ecg_value = struct.unpack('h',sensors[i+2:i+4])[0]
                gauge_value = struct.unpack('h',sensors[i+4:i+6])[0]
                thermistor_value = struct.unpack('h',sensors[i+6:i+8])[0]
                xaccel_value = struct.unpack('h',sensors[i+8:i+10])[0]
                yaccel_value = struct.unpack('h',sensors[i+10:i+12])[0]
                zaccel_value = struct.unpack('h',sensors[i+12:i+14])[0]
                
                row.append((ppg_value))
                row.append((ecg_value))
                row.append((gauge_value))
                row.append((thermistor_value))
                row.append(float(xaccel_value))
                row.append(float(yaccel_value))
                row.append(float(zaccel_value))
            
            writer.writerow(row)





file_path = "D:\ALL_DATA00.raw"
audio_data, time_data, sensor_data = extract_data_from_raw_file(file_path)

output_wav_file = 'C:/Users/kzail/Documents/CRITIAS/ExtractData/audio.wav'
save_audio_to_wav(audio_data, output_wav_file)

output_csv_file = "C:/Users/kzail/Documents/CRITIAS/ExtractData/data.csv"
save_data_to_csv(time_data, sensor_data, output_csv_file)

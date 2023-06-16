# Bio_ARP_sensor

Modification à faire dans "AudioStream.h" : 
	ligne 54 -> #define AUDIO_BLOCK_SAMPLES  48
	ligne 58 -> #define AUDIO_SAMPLE_RATE_EXACT 48000.0f

Lancer le script Python : b3_data_extractor
	Renseigner le chemin du fichier raw à extraire 
	Renseignez les chemins des fichier wav et csv 

	ligne 70 ->
			file_path = "D:\ALL_DATA00.raw"
			audio_data, time_data, sensor_data = extract_data_from_raw_file(file_path)

			output_wav_file = 'C:/Users/kzail/Documents/CRITIAS/ExtractData/audio.wav'
			save_audio_to_wav(audio_data, output_wav_file)

			output_csv_file = "C:/Users/kzail/Documents/CRITIAS/ExtractData/data.csv"
			save_data_to_csv(time_data, sensor_data, output_csv_file)



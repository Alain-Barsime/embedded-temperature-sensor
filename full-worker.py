import serial
import time
import paho.mqtt.client as mqtt


SERIAL_PORT = "COM11"
BAUD_RATE = 9600


MQTT_BROKER = "157.173.101.159"
MQTT_PORT = 1883
MQTT_TOPIC = "sensor/temperature"

MQTT_USERNAME = "user266"
MQTT_PASSWORD = "R7K@!ZQ2"

#24057 is the port


client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)

if MQTT_USERNAME and MQTT_PASSWORD:
    client.username_pw_set(MQTT_USERNAME, MQTT_PASSWORD)

client.connect(MQTT_BROKER, MQTT_PORT, 60)
client.loop_start()


ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)

time.sleep(2)  

print("System started... reading Arduino data")

while True:
    try:
        line = ser.readline().decode('utf-8').strip()

        if line:
            try:
                temp = float(line)

                print(f"Temperature: {temp}")

                client.publish(MQTT_TOPIC, temp)

            except ValueError:
                print("Ignored non-numeric:", line)

    except Exception as e:
        print("Error:", e)
        time.sleep(2)
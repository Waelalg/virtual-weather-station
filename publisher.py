# publisher.py
import json
import time
import random
from datetime import datetime, timezone
import paho.mqtt.client as mqtt

BROKER = "localhost"   # use localhost because docker-compose maps 1883 to host
PORT = 1883
TOPIC = "weather/station/1"
PUBLISH_INTERVAL = 2.0  # seconds

client = mqtt.Client(client_id="sim_publisher")

def generate_reading():
    temp = round(20 + random.gauss(0, 2) + (random.random()-0.5)*2, 2)
    hum  = round(50 + random.gauss(0, 5), 2)
    pres = round(1013 + random.gauss(0, 1), 2)
    return {
        "device_id": "station-1",
        "timestamp": datetime.now(timezone.utc).isoformat(),
        "temperature": temp,
        "humidity": hum,
        "pressure": pres
    }

def on_connect(client, userdata, flags, rc):
    print("Connected to broker, rc:", rc)

client.on_connect = on_connect
client.connect(BROKER, PORT, 60)
client.loop_start()

try:
    while True:
        payload = generate_reading()
        client.publish(TOPIC, json.dumps(payload), qos=1)
        print("Published:", payload)
        time.sleep(PUBLISH_INTERVAL)
except KeyboardInterrupt:
    client.loop_stop()
    client.disconnect()

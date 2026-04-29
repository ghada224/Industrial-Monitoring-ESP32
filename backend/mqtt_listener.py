import paho.mqtt.client as mqtt
import json
import time

# Simulator for the Grafana/InfluxDB backend
# This script listens to the MQTT broker and logs anomalies.

BROKER = "192.168.1.100"
TOPIC = "factory/alerts"

def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("Connected to MQTT Broker!")
        client.subscribe(TOPIC)
    else:
        print("Failed to connect, return code %d\n", rc)

def on_message(client, userdata, msg):
    payload = msg.payload.decode()
    try:
        data = json.loads(payload)
        if data.get("alert"):
            print(f"[🚨 ANOMALY DETECTED] Vibration: {data['vibration']}, Gas: {data['gas']}")
            # Here, we would normally push this data to an InfluxDB database 
            # so that Grafana can visualize it on a dashboard.
    except json.JSONDecodeError:
        print("Received malformed JSON")

if __name__ == "__main__":
    print("Starting Industrial Monitoring Backend...")
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message

    # client.connect(BROKER, 1883, 60)
    # client.loop_forever()
    
    print("Listening for anomalies (Simulator mode active)...")
    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        print("Backend shutting down.")

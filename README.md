# Virtual Weather Station

Simulated weather-station pipeline: **Python publisher → Mosquitto (MQTT) → Node-RED dashboard**. Runs locally with Docker Compose (no hardware).

## Repo layout
virtual-weather-station/
├─ docker-compose.yml
├─ mosquitto/config/mosquitto.conf
├─ nodered-flow.json
├─ publisher.py
└─ requirements.txt

markdown
Copy code

## Prerequisites
- Docker & Docker Compose
- Python 3.8+ and pip

## Quick start
1. Clone and enter repo:
```bash
git clone <repo-url>
cd virtual-weather-station
(Optional but recommended) Create & activate venv, install Python deps:

bash
Copy code
python -m venv .venv
# Windows:
.venv\Scripts\activate
# macOS / Linux:
source .venv/bin/activate

pip install -r requirements.txt
requirements.txt should contain:

Copy code
paho-mqtt
Start services:

bash
Copy code
docker compose up -d
Install Node-RED dashboard (one-time):

Browser: open http://localhost:1880 → Menu → Manage palette → Install → search node-red-dashboard → install

OR CLI (inside compose):

bash
Copy code
docker compose exec nodered bash
cd /data
npm install node-red-dashboard
exit
docker compose restart nodered
Import Node-RED flow:

In Node-RED Editor (http://localhost:1880) → Menu → Import → Clipboard → paste nodered-flow.json content → Import → Deploy.

Run the publisher:

bash
Copy code
python publisher.py
Publisher sends JSON every ~2s to weather/station/1.

Open dashboard:

bash
Copy code
http://localhost:1880/ui
Example payload
json
Copy code
{
  "device_id": "station-1",
  "timestamp": "2025-11-01T17:00:00Z",
  "temperature": 23.4,
  "humidity": 55.2,
  "pressure": 1013.2
}
Useful commands
Stop services:

bash
Copy code
docker compose down
View logs:

bash
Copy code
docker compose logs -f nodered
docker compose logs -f mosquitto
Install dashboard inside container (if needed):

bash
Copy code
docker compose exec nodered bash
cd /data
npm install node-red-dashboard
exit
docker compose restart nodered
Quick troubleshooting
Dashboard shows "Please add some UI nodes…": ensure node-red-dashboard is installed and the flow is deployed (re-import nodered-flow.json after installing).

No data on dashboard: confirm python publisher.py prints Published: {...} and the MQTT broker host in Node-RED mqtt config matches your setup (mosquitto when using Docker Compose; localhost if Node-RED runs locally).

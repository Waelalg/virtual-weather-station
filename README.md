# 🌦️ Virtual Weather Station (Node-RED + InfluxDB + Grafana)

A fully containerized IoT simulation system that generates virtual weather data, stores it in an InfluxDB time-series database, and visualizes it in Grafana dashboards in real time.

---

## 🚀 Project Overview

This project simulates a **Virtual Weather Station** using Docker containers.  
It demonstrates how IoT data can be **generated, stored, and visualized** with open-source tools.

### 🧠 Architecture

- **Node-RED** – Simulates temperature, humidity, and pressure readings and sends them to InfluxDB.  
- **InfluxDB** – Stores time-series data (weather readings).  
- **Grafana** – Visualizes the live data in interactive dashboards.

---

## 🧩 Technologies Used

| Tool | Purpose |
|------|----------|
| 🟧 Node-RED | Data generation and flow management |
| 🟢 InfluxDB | Time-series database |
| 🟦 Grafana | Real-time visualization |
| 🐳 Docker & Docker Compose | Container orchestration |

---

## ⚙️ Setup Instructions

### 1️⃣ Clone the Repository

```
git clone https://github.com/<your-username>/virtual-weather-station.git
cd virtual-weather-station
2️⃣ Start the Containers


docker-compose up -d
This will start:

Node-RED (port 1880)

InfluxDB (port 8086)

Grafana (port 3000)

Check running containers:



docker ps
3️⃣ Configure InfluxDB
You can create the database either with Docker CLI or cURL.

Option 1: Using Docker CLI


docker-compose exec influxdb influx -execute "CREATE DATABASE weather"
Option 2: Using cURL


curl -XPOST "http://localhost:8086/query" --data-urlencode "q=CREATE DATABASE weather"
4️⃣ Configure Node-RED
Open Node-RED: http://localhost:1880

Import your flows.json file (from this repo).

Open the InfluxDB node in the flow:

Server: influxdb:8086

Database: weather

Deploy the flow.

Open Node-RED Dashboard → check live generated weather data.

5️⃣ Configure Grafana
Open Grafana: http://localhost:3000

Default login: admin / admin (you’ll be asked to set a new password).

Add Data Source:

Type: InfluxDB

URL: http://influxdb:8086

Database: weather

Access: Server

Click Save & Test → should show “Data source is working”.

Create Dashboard:

New Dashboard → Add Panel.

Example Query (for Temperature):

sql

SELECT mean("temperature") FROM "weather" WHERE $timeFilter GROUP BY time($__interval) fill(null)
Repeat for humidity and pressure.

📊 Example Visualization
Metric	Query	Visualization
Temperature	SELECT mean("temperature") ...	Line graph
Humidity	SELECT mean("humidity") ...	Gauge or line graph
Pressure	SELECT mean("pressure") ...	Line graph

🧠 How It Works
Node-RED simulates data every few seconds.

Each reading is written into InfluxDB.

Grafana queries InfluxDB and displays charts updating in real time.

🧹 Useful Commands
Command	Description
docker-compose up -d	Start all containers
docker-compose down	Stop all containers
docker logs <container>	View container logs
docker exec -it influxdb /bin/	Access InfluxDB shell

🧾 .gitignore
Example .gitignore for this project:



# Ignore data volumes
influxdb/data/
grafana/data/

# Node-RED runtime data
node-red/.config*
node-red/node_modules/
node-red/*.log
node-red/package-lock.json

# Docker artifacts
*.pid
*.sock
.env
🧱 Folder Structure
cpp

virtual-weather-station/
│
├── docker-compose.yml
├── node-red/
│   ├── flows.json
│   └── settings.js
│
├── grafana/
│   ├── provisioning/ (optional)
│   └── dashboards/ (optional)
│
├── influxdb/
│   └── data/ (ignored)
│
├── README.md
└── .gitignore
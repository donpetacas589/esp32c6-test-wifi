const express = require('express');
const mqtt = require('mqtt');
const sqlite3 = require('sqlite3').verbose();
const cors = require('cors');
const fs = require('fs');
const path = require('path');

const app = express();
const PORT = 3000;

app.use(cors());
app.use(express.json());

// ─── Base de datos ─────────────────────────────────────────
const db = new sqlite3.Database(path.join(__dirname, 'metrics.db'), (err) => {
    if (err) console.error('DB Error:', err);
    else console.log('Base de datos conectada');
});

db.run(`
    CREATE TABLE IF NOT EXISTS metrics (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        rssi REAL,
        latency REAL,
        throughput REAL,
        jitter REAL,
        mps INTEGER,
        timestamp INTEGER,
        created_at DATETIME DEFAULT CURRENT_TIMESTAMP
    )
`);

// ─── Variables globales ────────────────────────────────────
let lastMetrics = {};

// ─── MQTT: Suscriptor a métricas WiFi ─────────────────────
const mqttClient = mqtt.connect('mqtt://localhost:1883', {
    reconnectPeriod: 5000
});

mqttClient.on('connect', () => {
    console.log('[MQTT] Conectado');
    mqttClient.subscribe('wifi/speedtest/metrics', (err) => {
        if (!err) console.log('[MQTT] Suscrito a wifi/speedtest/metrics');
    });
});

mqttClient.on('message', (topic, message) => {
    if (topic === 'wifi/speedtest/metrics') {
        try {
            const metrics = JSON.parse(message.toString());
            lastMetrics = metrics;

            // Guardar en BD
            db.run(
                'INSERT INTO metrics (rssi, latency, throughput, jitter, mps, timestamp) VALUES (?, ?, ?, ?, ?, ?)',
                [metrics.rssi, metrics.latency, metrics.throughput, metrics.jitter, metrics.mps, metrics.ts],
                function(err) {
                    if (err) console.error('Error guardando:', err);
                    else console.log('[DB] Métrica guardada, ID:', this.lastID);
                }
            );

            console.log('[Métrica] RSSI:', metrics.rssi, 'Latency:', metrics.latency, 'Throughput:', metrics.throughput);
        } catch (e) {
            console.error('[MQTT] Error parseando:', e);
        }
    }
});

// ─── Endpoints REST ────────────────────────────────────────

// GET /metrics/latest
app.get('/metrics/latest', (req, res) => {
    res.json(lastMetrics || {});
});

// GET /metrics/history?hours=24
app.get('/metrics/history', (req, res) => {
    const hours = req.query.hours || 24;
    const since = Date.now() - (hours * 3600 * 1000);

    db.all(
        'SELECT * FROM metrics WHERE created_at > datetime(?, \'unixepoch\', \'millisecond\') ORDER BY created_at DESC',
        [since],
        (err, rows) => {
            if (err) {
                res.status(500).json({ error: err.message });
            } else {
                res.json(rows || []);
            }
        }
    );
});

// GET /metrics/stats?hours=24
app.get('/metrics/stats', (req, res) => {
    const hours = req.query.hours || 24;
    const since = Date.now() - (hours * 3600 * 1000);

    db.get(
        `SELECT
            COUNT(*) as count,
            AVG(rssi) as avg_rssi,
            MIN(rssi) as min_rssi,
            MAX(rssi) as max_rssi,
            AVG(latency) as avg_latency,
            MIN(latency) as min_latency,
            MAX(latency) as max_latency,
            AVG(throughput) as avg_throughput,
            MIN(throughput) as min_throughput,
            MAX(throughput) as max_throughput,
            AVG(jitter) as avg_jitter,
            MAX(jitter) as max_jitter
        FROM metrics WHERE created_at > datetime(?, 'unixepoch', 'millisecond')`,
        [since],
        (err, row) => {
            if (err) {
                res.status(500).json({ error: err.message });
            } else {
                res.json(row || {});
            }
        }
    );
});

// GET /ping - Para prueba de latencia desde ESP32
app.get('/ping', (req, res) => {
    res.send('pong');
});

// GET /testfile - Para prueba de throughput desde ESP32
app.get('/testfile', (req, res) => {
    const size = parseInt(req.query.size) || 10240;
    const buffer = Buffer.alloc(size, 'x');
    res.send(buffer);
});

// ─── Iniciar servidor ────────────────────────────────────────
app.listen(PORT, () => {
    console.log(`[Express] Servidor escuchando en http://localhost:${PORT}`);
});

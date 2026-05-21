# WiFi 6 SpeedTest Dashboard

Sistema completo para realizar pruebas de velocidad WiFi 6 con ESP32-C6 y visualizar métricas en un dashboard.

## 📋 Componentes

### 1. **ESP32-C6 Firmware**
- Módulo `wifi_speedtest.cpp` que realiza pruebas periódicas
- Métricas: RSSI, Latencia, Throughput, Jitter
- Publica resultados en MQTT

### 2. **Backend (Node.js)**
- Servidor Express en puerto 3000
- Suscriptor MQTT
- Base de datos SQLite
- APIs REST para historial y estadísticas

### 3. **Frontend (React)**
- Dashboard interactivo en tiempo real
- Gráficos históricos
- Estadísticas agregadas

## 🚀 Instalación y Uso

### Prerequisites
- Node.js v16+ instalado
- Servidor MQTT (Mosquitto) corriendo
- ESP32-C6 con firmware compilado

### Backend

```bash
cd backend
npm install
npm start
```

El servidor estará disponible en `http://localhost:3000`

### Frontend

```bash
cd frontend
npm install
npm start
```

El dashboard se abrirá en `http://localhost:3000` (React dev server)

## 📊 Métricas

| Métrica | Descripción | Rango |
|---------|-------------|-------|
| **RSSI** | Potencia de señal WiFi | -120 a 0 dBm |
| **Latencia** | Tiempo de respuesta ping | > 0 ms |
| **Throughput** | Velocidad de descarga | Mbps |
| **Jitter** | Variación de latencia | ms |

## 📝 Configuración

### ESP32 (config.h)
```cpp
#define WIFI_TEST_INTERVAL_S   300      // Cada 5 minutos
#define WIFI_TEST_PING_COUNT   5        // 5 pings para jitter
```

### Backend (server.js)
```javascript
MQTT_BROKER = 'localhost:1883'  // Cambiar según necesidad
API_PORT = 3000
```

## 🔄 Flujo de Datos

```
ESP32 WiFi Test Module
    ↓
MQTT Broker (publish to wifi/speedtest/metrics)
    ↓
Backend Express Server (subscribes & stores)
    ↓
React Frontend (polls API every 5s)
    ↓
Dashboard Visualization
```

## 📱 API Endpoints

- `GET /metrics/latest` - Última métrica
- `GET /metrics/history?hours=24` - Histórico (últimas 24h)
- `GET /metrics/stats?hours=24` - Estadísticas
- `GET /ping` - Ping para prueba de latencia
- `GET /testfile?size=10240` - Descarga para prueba de throughput

## 🛠️ Troubleshooting

**ESP32 no se conecta a WiFi:**
- Verificar SSID y contraseña en `config.h`
- Verificar que el ESP32 está en rango de la red

**Backend no recibe MQTT:**
- Verificar que Mosquitto está corriendo
- Comprobar IP del broker en `server.js`
- Ver logs: `mosquitto_sub -t 'wifi/speedtest/metrics'`

**Frontend no carga datos:**
- Verificar que backend está corriendo en puerto 3000
- Comprobar CORS en `server.js`
- Abrir DevTools (F12) para ver errores

## 📦 Estructura del Proyecto

```
esp32c6_test_wifi/
├── src/
│   ├── main.cpp
│   ├── wifi_speedtest.cpp
│   └── gesture.cpp
├── include/
│   ├── config.h
│   └── wifi_speedtest.h
├── backend/
│   ├── server.js
│   ├── package.json
│   └── metrics.db
└── frontend/
    ├── src/
    │   ├── App.jsx
    │   ├── App.css
    │   └── components/
    │       ├── MetricsChart.jsx
    │       └── StatsPanel.jsx
    └── public/
        └── index.html
```

## 🎯 Próximas Mejoras

- [ ] Pruebas bidireccionales (upload + download)
- [ ] Comparación entre APs
- [ ] Alertas si velocidad < threshold
- [ ] Exportar datos a CSV/JSON
- [ ] Modo oscuro en dashboard
- [ ] Gráficos interactivos con Recharts

## 📄 Licencia

Proyecto de prueba para ESP32-C6

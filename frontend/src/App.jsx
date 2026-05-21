import React, { useState, useEffect } from 'react';
import axios from 'axios';
import { Line, Scatter } from 'react-chartjs-2';
import {
    Chart as ChartJS,
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend
} from 'chart.js';
import './App.css';
import StatsPanel from './components/StatsPanel';
import MetricsChart from './components/MetricsChart';

ChartJS.register(CategoryScale, LinearScale, PointElement, LineElement, Title, Tooltip, Legend);

const API_BASE = 'http://localhost:3000';

function App() {
    const [lastMetrics, setLastMetrics] = useState({});
    const [history, setHistory] = useState([]);
    const [stats, setStats] = useState({});
    const [timeRange, setTimeRange] = useState(24);
    const [loading, setLoading] = useState(true);

    // Obtener datos del servidor
    const fetchData = async () => {
        try {
            const [latest, hist, stat] = await Promise.all([
                axios.get(`${API_BASE}/metrics/latest`),
                axios.get(`${API_BASE}/metrics/history?hours=${timeRange}`),
                axios.get(`${API_BASE}/metrics/stats?hours=${timeRange}`)
            ]);

            setLastMetrics(latest.data);
            setHistory(hist.data);
            setStats(stat.data);
            setLoading(false);
        } catch (error) {
            console.error('Error fetching data:', error);
        }
    };

    useEffect(() => {
        fetchData();
        const interval = setInterval(fetchData, 5000); // Actualizar cada 5 segundos
        return () => clearInterval(interval);
    }, [timeRange]);

    if (loading) {
        return <div className="loading">Cargando datos...</div>;
    }

    return (
        <div className="app">
            <header className="header">
                <h1>📊 Dashboard WiFi 6 SpeedTest</h1>
                <p>ESP32-C6 | Métricas en Tiempo Real</p>
            </header>

            <div className="controls">
                <label>Rango de tiempo:</label>
                <select value={timeRange} onChange={(e) => setTimeRange(e.target.value)}>
                    <option value={1}>Última 1 hora</option>
                    <option value={6}>Últimas 6 horas</option>
                    <option value={24}>Últimas 24 horas</option>
                    <option value={168}>Última semana</option>
                </select>
            </div>

            {/* Métricas actuales */}
            <div className="metrics-grid">
                <div className="metric-card rssi">
                    <h3>Signal Strength</h3>
                    <p className="value">{lastMetrics.rssi?.toFixed(0)} dBm</p>
                    <p className="label">RSSI</p>
                </div>
                <div className="metric-card latency">
                    <h3>Latencia</h3>
                    <p className="value">{lastMetrics.latency?.toFixed(1)} ms</p>
                    <p className="label">Ping</p>
                </div>
                <div className="metric-card throughput">
                    <h3>Velocidad</h3>
                    <p className="value">{lastMetrics.throughput?.toFixed(2)} Mbps</p>
                    <p className="label">Throughput</p>
                </div>
                <div className="metric-card jitter">
                    <h3>Jitter</h3>
                    <p className="value">{lastMetrics.jitter?.toFixed(2)} ms</p>
                    <p className="label">Variación</p>
                </div>
            </div>

            {/* Estadísticas */}
            <StatsPanel stats={stats} />

            {/* Gráficos */}
            <MetricsChart history={history} />

            <footer>
                <p>Última actualización: {new Date().toLocaleTimeString()}</p>
            </footer>
        </div>
    );
}

export default App;

import React from 'react';

function StatsPanel({ stats }) {
    return (
        <div className="stats-panel">
            <h2>Estadísticas</h2>
            <div className="stats-grid">
                <div className="stat-item">
                    <h4>RSSI</h4>
                    <p>Promedio: <strong>{stats.avg_rssi?.toFixed(0)} dBm</strong></p>
                    <p>Mín: {stats.min_rssi?.toFixed(0)} | Máx: {stats.max_rssi?.toFixed(0)}</p>
                </div>
                <div className="stat-item">
                    <h4>Latencia</h4>
                    <p>Promedio: <strong>{stats.avg_latency?.toFixed(1)} ms</strong></p>
                    <p>Mín: {stats.min_latency?.toFixed(1)} | Máx: {stats.max_latency?.toFixed(1)}</p>
                </div>
                <div className="stat-item">
                    <h4>Throughput</h4>
                    <p>Promedio: <strong>{stats.avg_throughput?.toFixed(2)} Mbps</strong></p>
                    <p>Mín: {stats.min_throughput?.toFixed(2)} | Máx: {stats.max_throughput?.toFixed(2)}</p>
                </div>
                <div className="stat-item">
                    <h4>Jitter</h4>
                    <p>Promedio: <strong>{stats.avg_jitter?.toFixed(2)} ms</strong></p>
                    <p>Máximo: {stats.max_jitter?.toFixed(2)} ms</p>
                </div>
                <div className="stat-item">
                    <h4>Pruebas</h4>
                    <p>Total: <strong>{stats.count}</strong></p>
                </div>
            </div>
        </div>
    );
}

export default StatsPanel;

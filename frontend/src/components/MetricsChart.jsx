import React from 'react';
import { Line } from 'react-chartjs-2';

function MetricsChart({ history }) {
    const labels = history.map(h => new Date(h.created_at).toLocaleTimeString()).reverse();
    const rssiData = history.map(h => h.rssi).reverse();
    const latencyData = history.map(h => h.latency).reverse();
    const throughputData = history.map(h => h.throughput).reverse();
    const jitterData = history.map(h => h.jitter).reverse();

    const chartOptions = {
        responsive: true,
        plugins: {
            legend: { display: true },
            title: { display: true }
        },
        scales: {
            y: { beginAtZero: false }
        }
    };

    const rssiChart = {
        labels,
        datasets: [{
            label: 'RSSI (dBm)',
            data: rssiData,
            borderColor: 'rgb(75, 192, 192)',
            backgroundColor: 'rgba(75, 192, 192, 0.1)',
            tension: 0.1
        }]
    };

    const latencyChart = {
        labels,
        datasets: [{
            label: 'Latencia (ms)',
            data: latencyData,
            borderColor: 'rgb(255, 99, 132)',
            backgroundColor: 'rgba(255, 99, 132, 0.1)',
            tension: 0.1
        }]
    };

    const throughputChart = {
        labels,
        datasets: [{
            label: 'Throughput (Mbps)',
            data: throughputData,
            borderColor: 'rgb(54, 162, 235)',
            backgroundColor: 'rgba(54, 162, 235, 0.1)',
            tension: 0.1
        }]
    };

    const jitterChart = {
        labels,
        datasets: [{
            label: 'Jitter (ms)',
            data: jitterData,
            borderColor: 'rgb(255, 206, 86)',
            backgroundColor: 'rgba(255, 206, 86, 0.1)',
            tension: 0.1
        }]
    };

    return (
        <div className="charts-container">
            <div className="chart-item">
                <h3>Potencia de Señal (RSSI)</h3>
                <Line data={rssiChart} options={chartOptions} />
            </div>
            <div className="chart-item">
                <h3>Latencia</h3>
                <Line data={latencyChart} options={chartOptions} />
            </div>
            <div className="chart-item">
                <h3>Throughput</h3>
                <Line data={throughputChart} options={chartOptions} />
            </div>
            <div className="chart-item">
                <h3>Jitter</h3>
                <Line data={jitterChart} options={chartOptions} />
            </div>
        </div>
    );
}

export default MetricsChart;

# Lumina-X: Enterprise-Grade HFT Platform

## 🏗️ High-Level Architecture

Lumina-X is built on a distributed, microservices-based architecture designed for ultra-low latency and horizontal scalability.

```mermaid
graph TD
    User([User/Trader]) -->|REST/WS| Gateway[API Gateway]
    Gateway -->|Auth & Risk| RiskMgr[Risk Manager]
    RiskMgr -->|Validated Order| Kafka{Kafka Cluster}
    Kafka -->|Topic: orders_AAPL| Engine1[Matching Engine AAPL]
    Kafka -->|Topic: orders_TSLA| Engine2[Matching Engine TSLA]
    Engine1 -->|Trades| RocksDB1[(RocksDB AAPL)]
    Engine2 -->|Trades| RocksDB2[(RocksDB TSLA)]
    Engine1 -->|Updates| Gateway
    Engine2 -->|Updates| Gateway
    Gateway -->|Live Feed| User
```

## 🛠️ Technology Stack

- **Core Engine**: C++20 (Lock-free queues, Cache-conscious structures)
- **Networking**: Asio, httplib (REST/WebSocket)
- **Messaging**: Apache Kafka (Symbol sharding)
- **Persistence**: RocksDB (Disk-backed Order Book recovery)
- **Monitoring**: Prometheus & Grafana
- **Frontend**: React + Vite + Tailwind CSS (Glassmorphism UI)
- **Deployment**: Docker & Docker Compose

## 🔄 Data Flow

1. **Ingestion**: Gateway receives an order, validates the JWT, and performs pre-trade risk checks.
2. **Distribution**: Orders are published to symbol-specific Kafka topics (e.g., `lumina_orders_AAPL`).
3. **Matching**: Sharded engines consume from Kafka, execute matching logic in microseconds, and emit trade events.
4. **Persistence**: Every order and trade is asynchronously written to RocksDB for fault tolerance.
5. **Observation**: Metrics are scraped by Prometheus, and live updates are streamed to the Web UI via WebSockets.

# Lumina-X: Ultra-Low Latency Matching Engine

Lumina-X is a high-performance financial matching engine designed for high-frequency trading (HFT) environments, developed by **Aman Bhatti**. Built with C++20, it features lock-free concurrency, cache-conscious data structures, and a real-time observability dashboard.

## 🚀 Key Features

- **Ultra-Low Latency**: Optimized path for order matching with sub-microsecond latency.
- **Lock-Free Concurrency**: Uses SPSC (Single Producer Single Consumer) queues for zero-contention communication between the API Gateway and the Engine.
- **Risk Management**: Integrated real-time risk checks (fat-finger protection, balance verification).
- **Modern UI**: A premium React-based dashboard with real-time order book visualization and execution controls.
- **Scalable Architecture**: Decoupled Gateway and Matching Engine services.

## 🛠️ Technology Stack

- **Backend**: C++20, CMake, `cpp-httplib`, `nlohmann/json`, `asio`.
- **Frontend**: React 18, Vite, Tailwind CSS v4, Framer Motion, Lucide React.
- **Persistence**: RocksDB (optional integration).
- **Messaging**: Apache Kafka (Linux-only support).

## 📦 Project Structure

```text
├── common/             # Shared utilities and lock-free structures
├── dashboard/          # ImGui-based desktop dashboard
├── include/            # Header files
├── src/                # Backend implementation (Engine, Gateway)
├── tests/              # Unit and integration tests
└── web-ui/             # React-based web dashboard
```

## 🚀 Getting Started

### Prerequisites

- **Windows**: Visual Studio 2022 with C++ Desktop Development.
- **Frontend**: Node.js v18+ and npm.

### Backend Setup

1. Create a build directory:
   ```powershell
   mkdir build; cd build
   ```
2. Configure and build:
   ```powershell
   cmake .. -G "Visual Studio 17 2022" -A x64
   cmake --build . --config Release
   ```
3. Run the Gateway:
   ```powershell
   ./Release/lumina_gateway.exe
   ```

### Frontend Setup

1. Navigate to the UI folder:
   ```powershell
   cd web-ui
   ```
2. Install dependencies:
   ```powershell
   npm install
   ```
3. Start the dev server:
   ```powershell
   npm run dev
   ```

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

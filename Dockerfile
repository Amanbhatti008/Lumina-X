FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

# Install essential build tools and industrial dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    librocksdb-dev \
    librdkafka-dev \
    libprometheus-cpp-dev \
    libasio-dev \
    libssl-dev \
    zlib1g-dev \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy project files
COPY CMakeLists.txt .
COPY include/ ./include/
COPY common/ ./common/
COPY src/ ./src/

# Create build directory and compile
RUN mkdir build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    cmake --build . --target lumina_gateway lumina_engine -j$(nproc)

# Final runtime image
FROM ubuntu:22.04
ENV DEBIAN_FRONTEND=noninteractive

# Install runtime dependencies only
RUN apt-get update && apt-get install -y \
    librocksdb6.11 \
    librdkafka1 \
    libssl3 \
    zlib1g \
    libpqxx-7.4 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=0 /app/build/lumina_gateway /usr/local/bin/
COPY --from=0 /app/build/lumina_engine /usr/local/bin/

# Create state directory for RocksDB
RUN mkdir -p /app/state

CMD ["/bin/bash"]

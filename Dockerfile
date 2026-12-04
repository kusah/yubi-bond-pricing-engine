# Build stage
FROM ubuntu:24.04@sha256:168a88cc61bdd95c8f871e3903d4e0a525e340c2b28a70dadd6d1503ecc7c391 AS build

ARG DEBIAN_FRONTEND=noninteractive

ENV CC=gcc-13
ENV CXX=g++-13

RUN apt-get update && apt-get install -y --no-install-recommends \
    cmake=3.28.3-1build7 \
    make=4.3-4.1build2 \
    gcc-13=13.3.0-6ubuntu2~24.04.1 \
    g++-13=13.3.0-6ubuntu2~24.04.1 \
    libgtest-dev=1.14.0-1 \
    nlohmann-json3-dev=3.11.3-1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN cmake -S . -B build \
        -DCMAKE_BUILD_TYPE=Release \
        -DBUILD_BENCHMARKS=OFF \
    && cmake --build build --parallel 4 \
    && ctest --test-dir build --output-on-failure


# Runtime stage
FROM ubuntu:24.04@sha256:168a88cc61bdd95c8f871e3903d4e0a525e340c2b28a70dadd6d1503ecc7c391 AS runtime

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libstdc++6=14.2.0-4ubuntu2~24.04.1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=build /app/build/bond_engine /usr/local/bin/bond_engine
COPY data/market_snapshot.json /app/data/market_snapshot.json

ENTRYPOINT ["bond_engine"]

CMD ["price-market", "1000", "0.08", "2026-01-01", "2028-01-01", "1", "actual365fixed", "/app/data/market_snapshot.json"]

#!/usr/bin/env bash
set -euo pipefail

IMAGE="yubi-bond-pricing-engine:0.1.0"

echo "=== Building and testing Yubi Bond Pricing Engine ==="
docker build --progress=plain -t "$IMAGE" .

echo
echo "=== Running market-based bond pricing ==="
docker run --rm "$IMAGE"

echo
echo "=== Running price elasticity demand model ==="
docker run --rm "$IMAGE" demand 100 1000 110 900 120

echo
echo "=== End-to-end execution completed successfully ==="

# Secure Payment Instruction Engine

A small C++20 example of deterministic payment instruction decisions. It checks basic request fields, applies acceptance rules, detects duplicate keys during the lifetime of one engine instance, sends unclear screening results to review, and emits a masked audit event.

This is a portfolio project. It does not connect to banks, persist payment or idempotency data, replace an AML or sanctions screening system, or claim production compliance.

## What it does

- Requires an authenticated payer and a non-empty idempotency key.
- Checks that payer and payee account strings contain 8 to 34 alphanumeric characters and are different. This is syntax checking, not IBAN or account ownership validation.
- Accepts positive amounts up to `1,000,000,000` minor units and supports `SEK` and `EUR`.
- Holds instructions for manual review when the screening result is not clear.
- Tracks successfully accepted idempotency keys in memory for the lifetime of a `PaymentEngine` instance. A process restart clears this state; production retry safety requires durable, concurrency-safe storage.
- Emits an audit event with only the final four account characters on acceptance. Rejected, duplicate, and held outcomes use fixed event strings without account details.

## Build and run

Requirements: CMake 3.20 or newer and a compiler with C++20 support.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the demo executable:

```sh
./build/payment_demo
```

On Windows, the executable may be under `build/Debug` or `build/Release` when using a multi-configuration generator.

Expected output includes `decision=accepted` and an audit event with masked account suffixes.

## Docker

Build and run the demo in a container:

```sh
docker build -t secure-payment-instruction-engine .
docker run --rm secure-payment-instruction-engine
```

The image build configures and compiles the project and runs CTest before creating the runtime image.

## Project layout

```text
include/payment_engine/  Public API
src/                    Payment decision logic and demo
tests/                  CTest executable
docs/                   Requirements and security boundaries
.github/workflows/      Build and test workflow
```

See [requirements](docs/requirements.md) and [security and operations](docs/security-and-operations.md) for the full scope and operational limitations.

FROM gcc:14 AS build
WORKDIR /app
COPY . .
RUN cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure

FROM debian:bookworm-slim
COPY --from=build /app/build/payment_demo /usr/local/bin/payment_demo
ENTRYPOINT ["/usr/local/bin/payment_demo"]

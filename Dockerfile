# ---- Used by Render.com (or any Docker host) to run the project live ----
# Stage 1: compile the C++ code
FROM gcc:13 AS build
WORKDIR /app
COPY src ./src
RUN g++ -std=c++17 -O2 src/*.cpp -o ZakatCalculator -pthread -static

# Stage 2: small image that only runs the program
FROM debian:bookworm-slim
WORKDIR /app
COPY --from=build /app/ZakatCalculator .
COPY web ./web
ENV PORT=8080
EXPOSE 8080
CMD ["./ZakatCalculator"]

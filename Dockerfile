# ---- build stage: compile the pybind11 module -------------------------------
FROM python:3.12-slim AS build
RUN apt-get update && apt-get install -y --no-install-recommends \
      build-essential cmake git && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY CMakeLists.txt .
COPY include ./include
COPY src ./src
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j

# ---- runtime stage: just Python + the compiled .so -------------------------
FROM python:3.12-slim AS runtime
WORKDIR /app
COPY --from=build /app/build/*.so ./
COPY scripts ./scripts
COPY config ./config
# scripts/ add ../build to sys.path; the .so sits in /app, so add /app too.
ENV PYTHONPATH=/app
CMD ["python", "scripts/run_simulation.py"]

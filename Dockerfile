# syntax=docker/dockerfile:1

FROM gcc:13-bookworm
RUN apt-get update \
    && apt-get install -y --no-install-recommends qemu-system-x86 \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY . .
RUN make && make test-host
RUN useradd --system --uid 10001 --no-create-home kernel-cthulhu
USER 10001
CMD ["make", "smoke"]

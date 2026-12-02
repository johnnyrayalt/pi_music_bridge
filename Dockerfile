FROM debian:trixie

RUN apt-get update \
 && apt-get install -y --no-install-recommends build-essential procps \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
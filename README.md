# Memory Controller Modelling Using SystemC and TLM 2.0

`Initiator -> MemoryController -> Memory (1 KB)`

## Features
- TLM 2.0 blocking transport with generic payload
- Read and write transactions
- Address, command, length and byte-enable checks with error responses
- Simple timing: 5 ns controller decode + 20 ns memory access
- Self-checking initiator that verifies data and responses

## Setup (Ubuntu or Windows with WSL)
```bash
sudo apt update
sudo apt install build-essential libsystemc-dev
```
On Windows, run `wsl --install` in an administrator PowerShell, restart, then open the folder with the VS Code **WSL** extension.

## Run
```bash
make run
```

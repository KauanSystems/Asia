<br><br>

<a id="home"></a>
<p align="center">
  <img src="assets/logo/AsiaLogo.png" width="200" alt="Asia Logo.">
</p>

<h1 align="center">
  Asia - ToryShark Access Program.
</h1> <br>

<p align="center">
  A Dedicated client application for the ToryShark version control system. <br> Developed in C++, with a focus on performance, simplicity, and reliability. <br><br>
</p>

<p align="center">
  <img src="assets/badges/badge-cpp.svg" alt="C++">
  <img src="assets/badges/badge-linux.svg" alt="Linux Supported.">
  <img src="assets/badges/badge-cmake.svg" alt="CMake.">
</p> <br><br>

<div align="center">

[Architecture](#architecture) ·
[Project Structure](#project-structure) ·
[Technologies Used](#technologies-used) ·
[Roadmap](#roadmap) ·
[Baseboard](#baseboard)

</div> <br><br>

> [!IMPORTANT]
> Please note that this client application is still in the early stages of development and is therefore only available for Linux; it will be made available for other operating systems in future versions.

<br><br><br>

## Architecture:

<br> The project is divided into two main programs with clearly defined responsibilities: <br><br>

### Client Program (Asia):
A C++ command-line application for Linux responsible for capturing user intent, formatting commands, and sending them to a remote server via an IP address. It acts as an interface for issuing commands—such as requests to create directories for repositories—without handling direct execution on the remote file system or the full logic for version control. <br><br>

### <a href="https://github.com/KauanSystems/ToryShark">Server Program (ToryShark):</a>
A C++ application for Linux that listens for network connections, receives commands sent by the client, interprets the requests, and performs the corresponding operations within the server environment—such as creating repository directories. It establishes the foundation for receiving and dispatching network-based commands, providing a basis for future development toward storage and version control.

<br><br><br>

## Project Structure:

```text
.
│
├── assets/
│   ├── badges/
│   └── logo/
│
├── cmake/
│   └── config/
│
├── core
│   ├── include
│   │   ├── application/
│   │   ├── client/
│   │   └── registry/
│   │
│   └── src
│       ├── application/
│       ├── client/
│       ├── command/
│       └── registry/
│
├── program/
│   ├── include/
│   └── src/
│
├── .gitignore
├── CMakeLists.txt
├── LICENSE
├── Makefile
└── README.md
```

<br><br><br>

## Technologies Used:

- **Language:** C++.
- **Operating System:** Linux.
- **Networking:** POSIX Headers / IP-based communication.
- **Command Architecture:** Function dispatch for command extensibility.
- **Build System:** CMake and Makefile.

<br><br><br>

## Roadmap:

- [x] Object-oriented base structure and build pipeline (`CMake` / `Makefile`)
- [x] Function dispatch pattern for commands
- [x] Local client-server communication via network
- [x] Remote communication via IP address and initial creation of repository directories
- [ ] Authentication and access control via database for uploading and modifying files from the client side

<br><br><br><br><br>

<a id="baseboard"></a>
<p align="center">
    <img src="assets/logo/AsiaLogo.png" width="100" alt="Asia Logo.">
</p>

<h1 align="center">
  Asia - ToryShark Access Program.
</h1> <br>

<p align="center">
  Built with C++ Simple, Modern, and Powerful. <br><br>
</p>

<p align="center">
  <img src="assets/badges/badge-cpp.svg" alt="C++">
  <img src="assets/badges/badge-linux.svg" alt="Linux Supported.">
  <img src="assets/badges/badge-cmake.svg" alt="CMake.">
</p> <br>

<div align="center">

[Home](#home) ·
[Architecture](#architecture) ·
[Project Structure](#project-structure) ·
[Technologies Used](#technologies-used) ·
[Roadmap](#roadmap)

</div> <br><br>

<p align="center">
  Developed by Kauan Gomes (Drakkon).
</p>

<br><br><br><br><br>
# BSD-name (bname)

**A modern, portable replacement for `uname`. Because system information should be more than just a string.**

*Author: Hazardous (KernelFlare)*

*Document author: DeepSeek*

*Version: 26.10.11*

*License: BSD-3-Clause*

---

## What it is

`bname` (BSD-name) is a single-file C utility designed to replace and extend the classic POSIX `uname` command. 

While `uname` is a 1970s relic that only tells you the kernel name and architecture, `bname` gives you the actual hardware model, core counts (both online and physical), userland version, and a beautiful Neofetch-style panel (`-F`). 

It was originally built for HazardBSD (a FreeBSD-based distribution), but it is written with portability in mind. It uses `sysctl` on BSD systems and `/proc` on Linux, allowing it to act as a unified system information tool across different Unix-like environments.

Why not just use `neofetch` or `fastfetch`? Because `bname` weighs almost nothing, starts instantly, and can be used in scripts thanks to its clean, flag-based output (`-N`, `-A`, `-U`).

---

## Features & Flags

`bname` mimics `uname` but adds more useful data.

| Flag | Description |
|---|---|
| `-s` | Show kernel name (e.g., FreeBSD). |
| `-n` | Show network node hostname. |
| `-r` | Show kernel release. |
| `-v` | Show kernel version string. |
| `-m` | Show machine hardware architecture (e.g., amd64). |
| `-a` | Show all standard `uname` information at once. |

### Extended Flags (HazardBSD / KernelFlare additions)

*   `-F` — Show the Neofetch-style panel. **(Blocks other flags)**
*   `-A` — Print all available cores (Online / All). 
*   `-N` — Print the number of online processors. (A perfect `nproc` replacement).
*   `-p` — Show the processor model string (e.g., `AMD Ryzen 3 3200G`).
*   `-o` — Show userland operating system name (detects HazardBSD via `/etc/HBSD`).
*   `-b` — Show build ID. *(FreeBSD only)*
*   `-K` — Show kernel version integer. *(FreeBSD only)*
*   `-U` — Show userland version integer. *(FreeBSD only)*
---

## Building and Installing

`bname` is written in C99 and has no external dependencies beyond the C standard library and POSIX headers. 

Because of a quirk in how HTTP servers serve files without extensions (and for easier handling in `srcbox`), the Makefile is named **`Makefile.mk`**.

### Quick Build

To build the binary manually:

```sh
make -f Makefile.mk
```

##№ Install

To install it to the ChadBSD/HazardBSD prefix (`/usr/srcbox/bin`):

```sh
sudo make -f Makefile.mk install
```

To install it as a standard system utility (overriding uname), use:

```sh
sudo make -f Makefile.mk install PREFIX=/usr
```

---

## The Neofetch Panel (`-F`)

The most visually striking feature is `bname -F`. It reads CPU frequency, RAM, swap, user shell, and CPU model to generate a customized ANSI panel.

```text
$ bname -F                                                  
┌──────┤ Hazard ├──────┐ X tony
│ &#Xx   x****x X****x │ Xxxxxxxxx 
│ #...$  #..... #....X │ X OS on Kernel - FreeBSD on FreeBSD
│ @#X#@x ^====x #....X │ X Release - 15.2-RC1-p1
│ #....# .....# #....X │ X Proc, Arch - AMD Ryzen 3 3200G with Radeon Vega Graphics amd64
│ &$$$X^ ^xxxx^ #xxxx^ │ X Nodename - Netholder
│xx  x   x   xx_xx xxxx│ X Version - FreeBSD 15.2-RC1-p1 releng/15.2-n286791-aee1a77380c6 GENERIC
│X X X _X_X_ X^X^X X===│ X Shell at Input - /usr/local/bin/mksh at /dev/pts/7
│X  XX X* *X X X X Xxxx│ X Freq * Cores - 3600.00 MHZ * 4 CORES
└──────────────────────┘ X Total Ram + Swap Vol - 14219 + 38912 MB
                         X FreeBSD Kernel - 1502000
                         X FreeBSD Userland - 1502000
xXxXxXxXxXxXxXxXxXxXxXxX X bname ver - [26.10.11]

```
Hazard: This one was generated on my Main rig

### HazardBSD Detection

If bname detects a file at /etc/HBSD, it will override the userland OS name with HazardBSD and display the version as Rolling proto. On Linux, it reads /etc/os-release to identify the specific distribution.

---

## Known Limitations

- **NetBSD / OpenBSD Swap:** The current `VM_SWAPUSAGE` implementation is designed for the older monolithic structure. On newer NetBSD/OpenBSD systems, it may return `0` or incorrect data. This is a known issue and will be fixed using `swapctl(2)` in a future revision.
- **Linux Dependencies:** On Linux, frequency data relies on `/sys/devices/system/cpu/cpu0/cpufreq/cpuinfo_max_freq`. If the kernel does not expose this, frequency will show `0.00 MHZ`.
- **Static Linking:** The provided Makefile builds statically by default (`-static`). If your system lacks static libraries, remove `LDFLAGS` when compiling.

---

## Contact & Credits

- **Project:** KernelFlare / HazardBSD
- **Server source:** `/pub/KFmarket/ports/hazard.bname.stat` on the KernelFlare Tailscale
- **Bug reports:** `kernelflare@gmail.com`
- **Project page:** `kernelflare.brill-sidemirror.ts.net`

**Credits:**
`bname` (originally known as `flatfetch`) was created and is maintained by **Hazardous**. 
**DeepSeek** & **Gemini** assisted with code review, portability fixes (sysctl handling for BSD/Linux), **DeepSeek** is the author of this documentation.

---

## License

`bname` is part of the HazardBSD project. It is distributed under the **BSD-3-Clause** license.

You are free to use, modify, and distribute this software, provided that you retain the copyright notice and do not use the name of the author or the HazardBSD project to endorse or promote derived products without specific prior written permission.

---

*Seven flags, one panel, zero dependencies. Replacing uname since 2026.*

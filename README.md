# Deep Work

This is everything I built during 180 days of teaching myself systems programming in C. I'm a CSE student at UC Irvine, and I started this because I had a habit of getting into something, learning the basics fast, and moving on before I ever got really good at it. So I picked something hard and made myself stay with it.

It started with networking, turned into a task queue, and ended with a software renderer. Everything is plain C, plus a lot of man pages and a lot of segfaults.

I wrote about it week by week in my [Field Notes](https://ethanthornberg.dev/notes).

## What's in here

### Network (months 1 to 3)

- [month1](Network/month1/) is the basics. TCP and UDP from Beej's guide, a first try at reliable UDP that got messy because I didn't plan it, and then a chat server with usernames, DMs and commands. That chat server was the first thing I actually planned before writing code.
- [month2](Network/month2/) is the multiplayer game stuff. It starts with a UDP movement server that ticks at 30Hz, then turns into a treasure hunt game on a 100x100 map with scoring and a bot mode. After that I wrote a proxy that adds fake latency and packet loss, and at 100ms the game was almost unplayable. Fixing that meant ACKs and retransmits for the packets that matter, a connection handshake, and client side prediction with server corrections.
- [month3](Network/month3/) is a task queue. Clients submit jobs, a server queues them up, and worker processes run them. It started with simple text jobs, then real file transfers, then CSV parsing and image jobs. I load tested it with 1000 jobs and found out my machine stops letting me spawn workers somewhere around 1500.

### Graphics (months 4 and 5)

- [Graphics](Graphics/) is a software renderer with no graphics API. I wrote the math library first, then rasterization with a depth buffer, then Phong lighting, then texture mapping and shadow mapping. Every step of turning 3D points into pixels is written by hand. The notes and references I leaned on are in [Graphics/docs](Graphics/docs/).

## Running it

Each folder has its own README with the exact build commands. The network projects mostly look like this.

```bash
cd Network/month2/week2
gcc ...      # exact command is in that folder's README
./server     # terminal 1
./client     # terminal 2, open more for more players
```

The renderer uses SDL2 for the window, so you'll need that installed.

## Stuff that helped

- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- Glenn Fiedler's networking articles on [Gaffer on Games](https://gafferongames.com/)
- Gabriel Gambetta's [Client-Server Game Architecture](https://www.gabrielgambetta.com/client-server-game-architecture.html) series

## How I did it

The plan was 2.5 hours a day at 2pm with no phone. I tried hard not to copy code I didn't understand, and I learned in week 3 that planning before writing anything big saves a lot of pain.

If you want to talk about any of it, I'd love to chat. You can find me at [ethanthornberg.dev](https://ethanthornberg.dev).

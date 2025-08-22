# JETPACK

## Context and Project Goal

This was one of the many projects during my 2nd YEAR at EPITECH. The goal is to use the **SFML Library** and a **TCP Protocol** to learn how it works and acquire the fundamental skills of game development.

---

## Functional Objectives

- 🎮 Multiplayer gameplay
- 🖱️ Smooth player movement
- 🎧 Immersive visual and audio atmosphere
- 📦 Collectible coins and hazards
- 💬 Real-time server-client communication
- 📖 Competitive scoring system

---

## How to Play

- **Movement**: Use the keyboard to control the character.
- **Interact**: Collect coins and avoid hazards.
- **Ready Up**: Press `R` to signal readiness.

---

## Protocol Overview

The **Jetpack Joyride Multiplayer Protocol (JJMP)** is a custom TCP-based protocol designed for real-time multiplayer games. It facilitates communication between a central server and multiple clients, enabling position updates, collision detection, and disconnection handling.

### Key Features:
- Reliable delivery of position updates.
- Server-side collision detection.
- Notification of client disconnections.

### Message Format:
- **ID Assignment**: `ID <client_id>` (e.g., `ID 1`)
- **Position Update**: `<client_id> <x>,<y> <score> <life>` (e.g., `1 375.0,275.0`)
- **Disconnection Notification**: `DISCONNECT <client_id>` (e.g., `DISCONNECT 1`)
- **Collision Notification**: `COLLISION <client_id> <x>,<y>` (e.g., `COLLISION 1 375.0,600.0`)
- **Game State Change**: `START_GAME` or `END_GAME`
- **Player State Update**: `PLAYER_STATE <serialized_state>`
- **Map Data**: `MAP <map_data>`
- **Ready Status**: `READY`
- **Map Request**: `NEED_MAP`

---

## Credits

Project developed by **Swann Peri-Lunal**, **Loris Raimbault** and **Noa Gonzalez Gomez (Myself)**.
Assets: Original creations + free-to-use resources (Kenney, OpenGameArt…)

---

## Useful Links

- 📄 [Technical Document](./doc.txt)
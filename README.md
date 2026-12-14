# Kathmandu Battle Royale (Nepal Open-World BR)

A realistic open-world Battle Royale & tactical extraction game set in **Kathmandu Valley, Nepal**, built for **Unreal Engine 5 (UE5)** with **Solo / Duo / Squad** online multiplayer and **AI Bot backfill** for single-player and early launch.

## Project Vision
- **100% Real-World Terrain:** Built from real Kathmandu Valley elevation & 3D satellite/OSM map data (`27.7172° N, 85.3240° E`).
- **Photorealistic Visuals:** Unreal Engine 5 (`Nanite` + `Lumen` + `Quixel Megascans`) with dynamic Himalayan weather (fog, rain, blizzard safe zone).
- **Accessible Day-One Play:** Smart AI bots fill lobbies automatically so matches start instantly even with 1 real player, scaling seamlessly as real players join.

## Documentation
- [Game Design Document (GDD)](docs/GAME_DESIGN.md) — Map POIs, game modes, AI bots, missions, vehicles, weapons, and weather.
- [Unreal Engine 5 & Real Kathmandu Map Setup](docs/UE5_KATHMANDU_MAP_SETUP.md) — Exact steps to load real Kathmandu 3D terrain via Cesium for Unreal / OpenTopography + EOS multiplayer setup.

## Development Roadmap
1. **Phase 1 — Vertical Slice (MVP):** `2km × 2km` Kathmandu core (Thamel + Durbar Square + Swayambhunath hill), realistic third/first-person shooter controls, looting, 10–20 AI bots, 1 vehicle.
2. **Phase 2 — Battle Royale & Online:** Solo/Duo/Squad lobbies via Epic Online Services (EOS), Blizzard shrinking safe zone, revive system, helicopter drop-in.
3. **Phase 3 — Full Kathmandu Valley:** Expand to `4km × 4km` (Tribhuvan Airport, Boudhanath, Shivapuri hillside), ziplines, paragliders, Extraction & Convoy missions, anti-cheat & optimization.

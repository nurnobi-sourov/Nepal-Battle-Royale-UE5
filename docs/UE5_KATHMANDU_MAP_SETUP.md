# Unreal Engine 5 & Real Kathmandu Map Setup Guide

## 1. Prerequisites
- **Unreal Engine 5.4+** (install via Epic Games Launcher)
- **Git + Git LFS** (for large 3D assets, textures, and maps)
- **Free Accounts:**
  - [Cesium ion](https://ion.cesium.com/) (for real-world 3D terrain streaming)
  - [Epic Online Services (EOS)](https://dev.epicgames.com/) (for free Solo/Duo/Squad matchmaking & voice chat)

---

## 2. Loading 100% Real Kathmandu Terrain into UE5

### Option A: Fastest Photorealistic Method — Cesium for Unreal
1. Create a new UE5 project using the **Third Person** or **Lyra Starter Game** template (Lyra already includes multiplayer shooting, lobbies, and AI bots!).
2. Install the free **Cesium for Unreal** plugin from Fab / Unreal Marketplace and enable it in `Edit > Plugins`.
3. Open the **Cesium** panel, sign in to Cesium ion, and click **Add > Google Photorealistic 3D Tiles** (or **Cesium World Terrain + Bing Maps Aerial**).
4. Select `CesiumGeoreference` in the World Outliner and set the exact Kathmandu Valley coordinates:
   - **Origin Latitude:** `27.7172`
   - **Origin Longitude:** `85.3240`
   - **Origin Height:** `1400.0` (meters above sea level)
5. Place a `PlayerStart` above Thamel (`27.7154, 85.3123`) and press **Play**—you will drop directly into real 3D Kathmandu!

### Option B: Editable High-FPS Game Landscape — OpenTopography + OSM
For competitive 60+ FPS Battle Royale gameplay where you want full control over interiors, cover, and collisions:
1. Download a `4km × 4km` **30m/10m DEM Heightmap** of Kathmandu Valley from [OpenTopography](https://opentopography.org/) (`27.69°–27.73° N, 85.29°–85.34° E`).
2. Import the `.png` / `.r16` heightmap into UE5 via **Landscape Mode > Import from File**.
3. Export Kathmandu roads & building footprints from [OpenStreetMap](https://www.openstreetmap.org/) and import via UE5 **PCG (Procedural Content Generation)** or Blender-OSM.
4. Paint terrain and dress buildings with free **Quixel Megascans** assets (Himalayan rock, asphalt, brick, foliage).

---

## 3. Online Multiplayer (Solo / Duo / Squad) + AI Bots
- **Recommended Base:** Start from Epic's free **Lyra Starter Game** sample in UE5—it gives you production-grade multiplayer replication, weapons, health, HUD, and AI bots out of the box.
- **EOS Integration:** Enable the `OnlineSubsystemEOS` plugin for free cross-platform lobbies, party invites (Duo/Squad), and voice chat.
- **Bot Backfill:** Configure `GameMode` to spawn AI Controller pawns (`ALyraBotCreationComponent` or custom Behavior Tree) for any unfilled lobby slots when the match countdown hits zero.

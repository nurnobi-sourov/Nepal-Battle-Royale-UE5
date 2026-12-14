# Game Design Document — Kathmandu Battle Royale

## 1. Core Concept
**Genre:** Realistic Tactical Battle Royale + Extraction Missions  
**Setting:** Kathmandu Valley, Nepal (Real-world topography & iconic landmarks)  
**Modes:**
- **Battle Royale (Solo / Duo / Squad):** 32–64 players (real players + dynamic AI bot backfill).
- **Single-Player / Co-op Tactical Missions:** Offline/online playable missions against AI squads.

---

## 2. Kathmandu Map & Real-World POIs (`4km × 4km` Target, `2km × 2km` MVP)

| POI (Point of Interest) | Real Coordinates | Gameplay Role |
| :--- | :--- | :--- |
| **Thamel (Urban Core)** | `27.7154° N, 85.3123° E` | Dense alleys, rooftops, CQB (close-quarters combat), high loot density |
| **Kathmandu Durbar Square** | `27.7042° N, 85.3075° E` | Historic open plaza, high-risk mid-map choke point & sniper vantage points |
| **Swayambhunath (Monkey Temple Hill)** | `27.7149° N, 85.2903° E` | High-ground hilltop overlooking the valley; ideal for ziplines & paragliders |
| **Tribhuvan International Airport** | `27.6966° N, 85.3591° E` | Open runway, hangars, military-grade loot, vehicle & chopper spawns |
| **Boudhanath Stupa Area** | `27.7215° N, 85.3620° E` | Circular arena layout for intense late-game zone fights |
| **Shivapuri Mountain Highway** | `27.7900° N, 85.3800° E` | Steep winding off-road terrain, ambush points, convoy missions |

---

## 3. Unique Nepal Gameplay Mechanics
- **Himalayan Blizzard Safe Zone:** Instead of a generic blue wall, a freezing Himalayan snowstorm closes in—reducing visibility and causing hypothermia damage outside the safe zone.
- **Vertical Movement:** Paragliding off Swayambhunath & Shivapuri hills, mountain-to-rooftop ziplines, and steep off-road driving.
- **Vehicles:**
  - 4x4 Mountain Jeep (high torque for steep hills)
  - Dirt Bike / Royal Enfield-style Cruiser (fast alley & trail navigation)
  - Nepali Microbus / Safa Tempo (squad transport in urban streets)
  - Rescue Helicopter (drop-in & extraction events)
- **Local Immersion:** Prayer flags reacting to wind physics, dynamic valley fog/rain, local street stalls (momo/tea) for stamina/health boost.

---

## 4. AI Bot Backfill System (Day-One Playability)
To ensure matches start in under 15 seconds even with 1–5 real players:
- **Dynamic Lobby Fill:** Server waits 15–30 seconds for real players, then fills remaining slots with AI bots (UE5 Behavior Trees + Environment Query System / EQS).
- **Tiered Bot Difficulty:**
  - *Rookie Bots:* Loot, roam, engage with forgiving accuracy.
  - *Tactical Bots:* Use cover, flank in squads, revive downed bot teammates, rotate into the safe zone ahead of the blizzard.
- **Seamless Scaling:** As real player count grows, bot ratio automatically drops toward 0%.

---

## 5. Single-Player & Co-op Missions
1. **Extraction Raid:** Drop into Thamel/Airport, secure encrypted intel/artifact, survive AI ambush, and reach the extraction chopper before the blizzard hits.
2. **Mountain Convoy Ambush:** Intercept an armored 4x4 convoy winding up the Shivapuri mountain highway.
3. **Hilltop Rescue:** Infiltrate an AI-held outpost near Swayambhunath to rescue a downed squadmate and hold off waves until evac.

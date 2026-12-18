# Arquitectura de ChronoCrat

**ChronoCrat** es un videojuego 2.5D de acción/aventura y viajes en el tiempo desarrollado en **C++17** sobre **SFML 3.1.0**, utilizando la biblioteca **DeSiGNAR v4.0.1** (estructuras de datos: pila dinámica, árbol multicamino, tabla hash, arreglo dinámico y heaps) y **nlohmann/json** (`include/json.hpp`).

---

## 1. Compilación, Punto de Entrada y Configuración

- [`CMakeLists.txt`](CMakeLists.txt): Define el proyecto `ChronoCrat` con estándar C++17. Descarga automáticamente por `FetchContent` **SFML 3.1.0** (estático, con módulos Graphics y Audio) y **DeSiGNAR v4.0.1**. Compila todos los `.cpp` bajo `src/*.cpp` y copia `assets/` y `data/` junto al ejecutable en `build/bin/`.
- [`Makefile`](Makefile): Provee los objetivos `configure`, `build`, `run` y `clean`; deja que CMake seleccione el generador nativo sobre `build/`.
- [`README.md`](README.md): Documenta requisitos, compilación, configuración centralizada y controles de inventario/tienda.
- [`.gitignore`](.gitignore): Excluye artefactos de compilación (`build/`), binarios, configuraciones temporales de IDE y la carpeta `saves/`.
- [`src/main.cpp`](src/main.cpp): Punto de entrada; instancia `Game` y ejecuta `game.run()`.
- [`include/GameConfig/`](include/GameConfig/): Organiza las configuraciones en encabezados compartidos y encabezados por nivel (`PastLevel1`, `PastLevel2`, `PastLevel3`, `PresentPandemic`, `PresentLevel2`, `PresentLevel3`, `FutureLevel1`, `FutureLevel2`, `FutureMiniBoss` y `FinalBoss`). [`Shared.hpp`](include/GameConfig/Shared.hpp) conserva los tipos base (`Rect`, `CollisionObstacle`, `MapPoint`) y la configuración común de entidades, enemigos, HUD y UI. [`include/GameConfig.hpp`](include/GameConfig.hpp) funciona como agregador retrocompatible de esos encabezados.

---

## 2. Mapa Completo de Archivos del Proyecto

### 2.1 Núcleo, Entidades y Tienda
- [`include/Game.hpp`](include/Game.hpp) / [`src/ADMINISTRADORES/Game.cpp`](src/ADMINISTRADORES/Game.cpp)
- [`include/levels/LevelStateRegistry.hpp`](include/levels/LevelStateRegistry.hpp) / [`src/levels/LevelStateRegistry.cpp`](src/levels/LevelStateRegistry.cpp): Registra las fábricas concretas de niveles en `LevelTree`; `Game` invoca el registro al inicializarse.
- [`include/transitions/IrisTransition.hpp`](include/transitions/IrisTransition.hpp) / [`src/transitions/IrisTransition.cpp`](src/transitions/IrisTransition.cpp): Actualiza y dibuja el cierre/apertura circular; `Game` coordina eventos y callback.
- [`include/State.hpp`](include/State.hpp)
- [`include/Entity.hpp`](include/Entity.hpp) / [`src/ADMINISTRADORES/Entity.cpp`](src/ADMINISTRADORES/Entity.cpp)
- [`include/Player.hpp`](include/Player.hpp) / [`src/ADMINISTRADORES/Player.cpp`](src/ADMINISTRADORES/Player.cpp)
- [`include/ShopUpgrade.hpp`](include/ShopUpgrade.hpp)
- [`include/shop/UpgradeCatalog.hpp`](include/shop/UpgradeCatalog.hpp) / [`src/shop/UpgradeCatalog.cpp`](src/shop/UpgradeCatalog.cpp): Define los datos inmutables del catálogo.
- [`include/shop/ShopSystem.hpp`](include/shop/ShopSystem.hpp) / [`src/shop/ShopSystem.cpp`](src/shop/ShopSystem.cpp): Administra saldo, compras, mejoras, armas desbloqueadas y botiquines; `Game` coordina su ciclo de vida y los estados de tienda lo consultan.
- [`include/json.hpp`](include/json.hpp)

### 2.2 Managers (`managers/`)
- [`include/managers/Animation.hpp`](include/managers/Animation.hpp) / [`src/managers/Animation.cpp`](src/managers/Animation.cpp)
- [`include/managers/AudioManager.hpp`](include/managers/AudioManager.hpp) / [`src/managers/AudioManager.cpp`](src/managers/AudioManager.cpp)
- [`include/managers/GameSaveAdapter.hpp`](include/managers/GameSaveAdapter.hpp) / [`src/managers/GameSaveAdapter.cpp`](src/managers/GameSaveAdapter.cpp): Convierte el progreso de niveles y tienda a/desde `SaveData`; no realiza operaciones de archivo.
- [`include/managers/PlayerStatusEffectSystem.hpp`](include/managers/PlayerStatusEffectSystem.hpp) / [`src/managers/PlayerStatusEffectSystem.cpp`](src/managers/PlayerStatusEffectSystem.cpp)
- [`include/managers/Savemanager.hpp`](include/managers/Savemanager.hpp) / [`src/managers/Savemanager.cpp`](src/managers/Savemanager.cpp)

### 2.3 Estados de Interfaz, Menús y Cinemáticas (`States/`)
- [`include/States/Menu.hpp`](include/States/Menu.hpp) / [`src/States/Menu.cpp`](src/States/Menu.cpp)
- [`include/States/VideoIntroState.hpp`](include/States/VideoIntroState.hpp) / [`src/States/VideoIntroState.cpp`](src/States/VideoIntroState.cpp)
- [`include/States/LobbyState.hpp`](include/States/LobbyState.hpp) / [`src/States/LobbyState.cpp`](src/States/LobbyState.cpp)
- [`include/States/LevelSelectionMenu.hpp`](include/States/LevelSelectionMenu.hpp) / [`src/States/LevelSelectionMenu.cpp`](src/States/LevelSelectionMenu.cpp)
- [`include/States/ShopRoomState.hpp`](include/States/ShopRoomState.hpp) / [`src/States/ShopRoomState.cpp`](src/States/ShopRoomState.cpp)
- [`include/States/UpgradeShopState.hpp`](include/States/UpgradeShopState.hpp) / [`src/States/UpgradeShopState.cpp`](src/States/UpgradeShopState.cpp)
- [`include/States/OptionsState.hpp`](include/States/OptionsState.hpp) / [`src/States/OptionsState.cpp`](src/States/OptionsState.cpp)
- [`include/States/LevelResultState.hpp`](include/States/LevelResultState.hpp) / [`src/States/LevelResultState.cpp`](src/States/LevelResultState.cpp)
- [`include/States/SaveSlotState.hpp`](include/States/SaveSlotState.hpp) / [`src/States/SaveSlotState.cpp`](src/States/SaveSlotState.cpp)
- [`include/States/SettingsState.hpp`](include/States/SettingsState.hpp) / [`src/States/SettingsState.cpp`](src/States/SettingsState.cpp)
- [`include/States/CreditsState.hpp`](include/States/CreditsState.hpp) / [`src/States/CreditsState.cpp`](src/States/CreditsState.cpp)

### 2.4 Ítems e Inventario (`item/`)
- Base y fábrica:
  - [`include/item/Item.hpp`](include/item/Item.hpp) / [`src/item/Item.cpp`](src/item/Item.cpp)
  - [`include/item/ItemFactory.hpp`](include/item/ItemFactory.hpp) / [`src/item/ItemFactory.cpp`](src/item/ItemFactory.cpp)
  - [`include/item/Inventory.hpp`](include/item/Inventory.hpp) / [`src/item/Inventory.cpp`](src/item/Inventory.cpp)
  - [`include/item/InventoryHud.hpp`](include/item/InventoryHud.hpp) / [`src/item/InventoryHud.cpp`](src/item/InventoryHud.cpp)
- Armas de fuego y cuerpo a cuerpo:
  - [`include/item/Weapon.hpp`](include/item/Weapon.hpp) / [`src/item/Weapon.cpp`](src/item/Weapon.cpp)
  - [`include/item/MeleeWeaponItem.hpp`](include/item/MeleeWeaponItem.hpp) / [`src/item/MeleeWeaponItem.cpp`](src/item/MeleeWeaponItem.cpp)
  - [`include/item/BoneItem.hpp`](include/item/BoneItem.hpp) / [`src/item/BoneItem.cpp`](src/item/BoneItem.cpp)
  - [`include/item/KnifeItem.hpp`](include/item/KnifeItem.hpp) / [`src/item/KnifeItem.cpp`](src/item/KnifeItem.cpp)
  - [`include/item/SwordItem.hpp`](include/item/SwordItem.hpp) / [`src/item/SwordItem.cpp`](src/item/SwordItem.cpp)
  - [`include/item/AxeItem.hpp`](include/item/AxeItem.hpp) / [`src/item/AxeItem.cpp`](src/item/AxeItem.cpp)
- Equipo defensivo y consumibles:
  - [`include/item/DefensiveEquipmentItem.hpp`](include/item/DefensiveEquipmentItem.hpp) / [`src/item/DefensiveEquipmentItem.cpp`](src/item/DefensiveEquipmentItem.cpp)
  - [`include/item/MaskItem.hpp`](include/item/MaskItem.hpp) / [`src/item/MaskItem.cpp`](src/item/MaskItem.cpp)
  - [`include/item/Medkit.hpp`](include/item/Medkit.hpp) / [`src/item/Medkit.cpp`](src/item/Medkit.cpp)
  - [`include/item/PotionItem.hpp`](include/item/PotionItem.hpp) / [`src/item/PotionItem.cpp`](src/item/PotionItem.cpp)
  - [`include/item/CoinItem.hpp`](include/item/CoinItem.hpp) / [`src/item/CoinItem.cpp`](src/item/CoinItem.cpp)

### 2.5 Enemigos e Inteligencia Artificial (`enemies/`)
- **Compartidos (`shared/`)**:
  - [`include/enemies/shared/BehaviorTree.hpp`](include/enemies/shared/BehaviorTree.hpp) / [`src/enemies/shared/BehaviorTree.cpp`](src/enemies/shared/BehaviorTree.cpp)
  - [`include/enemies/shared/Enemy.hpp`](include/enemies/shared/Enemy.hpp) / [`src/enemies/shared/Enemy.cpp`](src/enemies/shared/Enemy.cpp)
  - [`include/enemies/shared/EnemyFactory.hpp`](include/enemies/shared/EnemyFactory.hpp) / [`src/enemies/shared/EnemyFactory.cpp`](src/enemies/shared/EnemyFactory.cpp)
  - [`include/enemies/shared/Bullet.hpp`](include/enemies/shared/Bullet.hpp) / [`src/enemies/shared/Bullet.cpp`](src/enemies/shared/Bullet.cpp)
  - [`include/enemies/shared/FinalBoss.hpp`](include/enemies/shared/FinalBoss.hpp) / [`src/enemies/shared/FinalBoss.cpp`](src/enemies/shared/FinalBoss.cpp)
- **Era 1 — Pasado (`era1/`)**:
  - [`include/enemies/era1/Soldier.hpp`](include/enemies/era1/Soldier.hpp) / [`src/enemies/era1/Soldier.cpp`](src/enemies/era1/Soldier.cpp)
  - [`include/enemies/era1/Caveman.hpp`](include/enemies/era1/Caveman.hpp) / [`src/enemies/era1/Caveman.cpp`](src/enemies/era1/Caveman.cpp)
  - [`include/enemies/era1/Dinosaur.hpp`](include/enemies/era1/Dinosaur.hpp) / [`src/enemies/era1/Dinosaur.cpp`](src/enemies/era1/Dinosaur.cpp)
  - [`include/enemies/era1/Knight.hpp`](include/enemies/era1/Knight.hpp) / [`src/enemies/era1/Knight.cpp`](src/enemies/era1/Knight.cpp)
  - [`include/enemies/era1/Dragon.hpp`](include/enemies/era1/Dragon.hpp) / [`src/enemies/era1/Dragon.cpp`](src/enemies/era1/Dragon.cpp), [`src/enemies/era1/DragonUpdate.cpp`](src/enemies/era1/DragonUpdate.cpp), [`src/enemies/era1/DragonEffects.cpp`](src/enemies/era1/DragonEffects.cpp), [`src/enemies/era1/DragonHud.cpp`](src/enemies/era1/DragonHud.cpp)
- **Era 2 — Presente (`era2/`)**:
  - [`include/enemies/era2/Scientist.hpp`](include/enemies/era2/Scientist.hpp) / [`src/enemies/era2/Scientist.cpp`](src/enemies/era2/Scientist.cpp)
  - [`include/enemies/era2/Serpent.hpp`](include/enemies/era2/Serpent.hpp) / [`src/enemies/era2/Serpent.cpp`](src/enemies/era2/Serpent.cpp)
  - [`include/enemies/era2/PresentGuard.hpp`](include/enemies/era2/PresentGuard.hpp) / [`src/enemies/era2/PresentGuard.cpp`](src/enemies/era2/PresentGuard.cpp)
  - [`include/enemies/era2/Tank.hpp`](include/enemies/era2/Tank.hpp) / [`src/enemies/era2/Tank.cpp`](src/enemies/era2/Tank.cpp); sus parámetros de sprites, salud, movimiento, proyectiles y destrucción se configuran en [`data/tank.json`](data/tank.json).
  - [`include/enemies/era2/MaduroBoss.hpp`](include/enemies/era2/MaduroBoss.hpp) / [`src/enemies/era2/MaduroBoss.cpp`](src/enemies/era2/MaduroBoss.cpp)
- **Era 3 — Futuro (`era3/`)**:
  - [`include/enemies/era3/Robot.hpp`](include/enemies/era3/Robot.hpp) / [`src/enemies/era3/Robot.cpp`](src/enemies/era3/Robot.cpp)
  - [`include/enemies/era3/Infected.hpp`](include/enemies/era3/Infected.hpp) / [`src/enemies/era3/Infected.cpp`](src/enemies/era3/Infected.cpp)
  - [`include/enemies/era3/Chavezneitor.hpp`](include/enemies/era3/Chavezneitor.hpp) / [`src/enemies/era3/Chavezneitor.cpp`](src/enemies/era3/Chavezneitor.cpp)

### 2.6 Niveles y Utilidades de Escena (`levels/`)
- Base, árbol y efectos:
  - [`include/levels/LevelState.hpp`](include/levels/LevelState.hpp) / [`src/levels/LevelState.cpp`](src/levels/LevelState.cpp)
  - [`include/levels/LevelState/EraGemCinematicSystem.hpp`](include/levels/LevelState/EraGemCinematicSystem.hpp) / [`src/levels/LevelState/EraGemCinematicSystem.cpp`](src/levels/LevelState/EraGemCinematicSystem.cpp)
  - [`include/levels/LevelState/EraGemRenderState.hpp`](include/levels/LevelState/EraGemRenderState.hpp)
  - [`include/levels/LevelState/EraGemRenderer.hpp`](include/levels/LevelState/EraGemRenderer.hpp) / [`src/levels/LevelState/EraGemRenderer.cpp`](src/levels/LevelState/EraGemRenderer.cpp)
  - [`include/levels/LevelState/EraGemCinematicRenderer.hpp`](include/levels/LevelState/EraGemCinematicRenderer.hpp) / [`src/levels/LevelState/EraGemCinematicRenderer.cpp`](src/levels/LevelState/EraGemCinematicRenderer.cpp)
  - [`include/levels/LevelState/PlayerDamageFlash.hpp`](include/levels/LevelState/PlayerDamageFlash.hpp) / [`src/levels/LevelState/PlayerDamageFlash.cpp`](src/levels/LevelState/PlayerDamageFlash.cpp)
  - [`include/levels/LevelState/LevelRewardSystem.hpp`](include/levels/LevelState/LevelRewardSystem.hpp) / [`src/levels/LevelState/LevelRewardSystem.cpp`](src/levels/LevelState/LevelRewardSystem.cpp)
  - [`include/levels/LevelState/LevelHudRenderer.hpp`](include/levels/LevelState/LevelHudRenderer.hpp) / [`src/levels/LevelState/LevelHudRenderer.cpp`](src/levels/LevelState/LevelHudRenderer.cpp)
  - [`include/levels/LevelState/LevelEncounterSystem.hpp`](include/levels/LevelState/LevelEncounterSystem.hpp) / [`src/levels/LevelState/LevelEncounterSystem.cpp`](src/levels/LevelState/LevelEncounterSystem.cpp)
  - [`include/levels/LevelState/LevelSceneSystem.hpp`](include/levels/LevelState/LevelSceneSystem.hpp) / [`src/levels/LevelState/LevelSceneSystem.cpp`](src/levels/LevelState/LevelSceneSystem.cpp)
  - [`include/levels/LevelTree.hpp`](include/levels/LevelTree.hpp) / [`src/levels/LevelTree.cpp`](src/levels/LevelTree.cpp)
  - [`include/levels/FinalBossLevel.hpp`](include/levels/FinalBossLevel.hpp) / [`src/levels/FinalBoss/FinalBossLevel.cpp`](src/levels/FinalBoss/FinalBossLevel.cpp)
  - [`include/levels/FinalBossEncounterDirector.hpp`](include/levels/FinalBossEncounterDirector.hpp) / [`src/levels/FinalBoss/FinalBossEncounterDirector.cpp`](src/levels/FinalBoss/FinalBossEncounterDirector.cpp)
  - [`include/levels/FinalBossEncounterFlow.hpp`](include/levels/FinalBossEncounterFlow.hpp) / [`src/levels/FinalBoss/FinalBossEncounterFlow.cpp`](src/levels/FinalBoss/FinalBossEncounterFlow.cpp)
  - [`include/levels/FinalBossEffects.hpp`](include/levels/FinalBossEffects.hpp) / [`src/levels/FinalBoss/FinalBossEffects.cpp`](src/levels/FinalBoss/FinalBossEffects.cpp)
  - [`include/levels/FinalBossHudRenderer.hpp`](include/levels/FinalBossHudRenderer.hpp) / [`src/levels/FinalBoss/FinalBossHudRenderer.cpp`](src/levels/FinalBoss/FinalBossHudRenderer.cpp)
  - [`include/LightningBeamEffect.hpp`](include/LightningBeamEffect.hpp) / [`src/levels/LightningBeamEffect.cpp`](src/levels/LightningBeamEffect.cpp)
- Pasado (`level_past/`):
  - [`include/levels/level_past/Level1.hpp`](include/levels/level_past/Level1.hpp) / [`src/levels/level_past/Level1.cpp`](src/levels/level_past/Level1.cpp)
  - [`include/levels/level_past/PastLevel2.hpp`](include/levels/level_past/PastLevel2.hpp) / [`src/levels/level_past/PastLevel2.cpp`](src/levels/level_past/PastLevel2.cpp)
  - [`include/levels/level_past/PastLevel3.hpp`](include/levels/level_past/PastLevel3.hpp) / [`src/levels/level_past/PastLevel3.cpp`](src/levels/level_past/PastLevel3.cpp)
- Presente (`Level_present/`):
  - [`include/levels/Level_present/level2.hpp`](include/levels/Level_present/level2.hpp) / [`src/levels/Level_present/level2.cpp`](src/levels/Level_present/level2.cpp)
  - [`include/levels/Level_present/level2_present.hpp`](include/levels/Level_present/level2_present.hpp) / [`src/levels/Level_present/level2_present.cpp`](src/levels/Level_present/level2_present.cpp)
  - [`include/levels/Level_present/level3_present.hpp`](include/levels/Level_present/level3_present.hpp) / [`src/levels/Level_present/level3_present.cpp`](src/levels/Level_present/level3_present.cpp)
  - [`include/levels/Level_present/Mask.hpp`](include/levels/Level_present/Mask.hpp) / [`src/levels/Level_present/Mask.cpp`](src/levels/Level_present/Mask.cpp)
- Futuro (`Level_future/` y `Level_Future/`):
  - [`include/levels/Level_future/FutureLevel1.hpp`](include/levels/Level_future/FutureLevel1.hpp) / [`src/levels/Level_Future/FutureLevel1.cpp`](src/levels/Level_Future/FutureLevel1.cpp)
  - [`include/levels/Level_future/FutureLevel2EncounterDirector.hpp`](include/levels/Level_future/FutureLevel2EncounterDirector.hpp) / [`src/levels/Level_Future/FutureLevel2EncounterDirector.cpp`](src/levels/Level_Future/FutureLevel2EncounterDirector.cpp)
  - [`include/levels/Level_future/FutureMiniBossEncounterDirector.hpp`](include/levels/Level_future/FutureMiniBossEncounterDirector.hpp) / [`src/levels/Level_Future/FutureMiniBossEncounterDirector.cpp`](src/levels/Level_Future/FutureMiniBossEncounterDirector.cpp)
  - [`include/levels/Level_future/ChavezneitorReinforcement.hpp`](include/levels/Level_future/ChavezneitorReinforcement.hpp) / [`src/levels/Level_Future/ChavezneitorReinforcement.cpp`](src/levels/Level_Future/ChavezneitorReinforcement.cpp)
  - [`include/levels/Level_future/FutureMiniBossHudRenderer.hpp`](include/levels/Level_future/FutureMiniBossHudRenderer.hpp) / [`src/levels/Level_Future/FutureMiniBossHudRenderer.cpp`](src/levels/Level_Future/FutureMiniBossHudRenderer.cpp)
  - [`include/levels/Level_future/FutureMiniBossOrbitalStrikeSystem.hpp`](include/levels/Level_future/FutureMiniBossOrbitalStrikeSystem.hpp) / [`src/levels/Level_Future/FutureMiniBossOrbitalStrikeSystem.cpp`](src/levels/Level_Future/FutureMiniBossOrbitalStrikeSystem.cpp)
  - [`include/levels/Level_future/FutureMiniBossEffects.hpp`](include/levels/Level_future/FutureMiniBossEffects.hpp) / [`src/levels/Level_Future/FutureMiniBossEffects.cpp`](src/levels/Level_Future/FutureMiniBossEffects.cpp)
  - [`include/levels/Level_future/ExplosiveBarrel.hpp`](include/levels/Level_future/ExplosiveBarrel.hpp) / [`src/levels/Level_Future/ExplosiveBarrel.cpp`](src/levels/Level_Future/ExplosiveBarrel.cpp)
  - [`include/levels/Level_future/GiantWorm.hpp`](include/levels/Level_future/GiantWorm.hpp) / [`src/levels/Level_Future/GiantWorm.cpp`](src/levels/Level_Future/GiantWorm.cpp)
  - [`include/levels/Level_future/FutureLevel2.hpp`](include/levels/Level_future/FutureLevel2.hpp) / [`src/levels/Level_Future/FutureLevel2.cpp`](src/levels/Level_Future/FutureLevel2.cpp)
  - [`include/levels/Level_future/FutureMiniBoss.hpp`](include/levels/Level_future/FutureMiniBoss.hpp) / [`src/levels/Level_Future/FutureMiniBoss.cpp`](src/levels/Level_Future/FutureMiniBoss.cpp)

### 2.7 Datos, Guardados y Recursos (`data/`, `saves/`, `assets/`)
- **`data/` (15 JSON activos y 1 legado)**: [`heroe.json`](data/heroe.json), [`jefe_final.json`](data/jefe_final.json), [`enemigo.json`](data/enemigo.json), [`cavernicola_melee.json`](data/cavernicola_melee.json), [`cavernicola_lancero.json`](data/cavernicola_lancero.json), [`dinosaurio.json`](data/dinosaurio.json), [`knight.json`](data/knight.json), [`dragon_medieval.json`](data/dragon_medieval.json), [`cientifico1.json`](data/cientifico1.json), [`tank.json`](data/tank.json), [`robot.json`](data/robot.json), [`mordedor.json`](data/mordedor.json), [`machetero.json`](data/machetero.json), [`soldado_futuro.json`](data/soldado_futuro.json) y [`chavezneitor.json`](data/chavezneitor.json) son las configuraciones activas. [`entities.json`](data/entities.json) se conserva en la carpeta, pero no lo carga el código actual.
- **`saves/` (3 ranuras)**: [`slot1.json`](saves/slot1.json), [`slot2.json`](saves/slot2.json), [`slot3.json`](saves/slot3.json).
- **`assets/` (194 archivos)**:
  - `assets/armas/`: iconos y sprites de pistola, rifle, escopeta y ametralladora.
  - `assets/era1/`: `guerra/` (`germany1945.png`, `mp40.jpeg`, `soldado/`), `medieval/` (`medieval.png`, `caballero_*`, `dragon/`), `prehistoria/` (`prehistoria.png`, `cavernicola_*`, `dinosaurio_*`).
  - `assets/level_pandemia/`: fondo de pandemia, sprites del jugador (con/sin tapabocas y modo fuego), científicos transparentes, `serpiente_murcielago_*`, pociones, moneda, tapabocas, inyección y tubo de virus.
  - `assets/level_maduro/`: `ciudad_nocturna.png`, `maduro.png`, `bomba_lacrimogena_320x64.png`, `francotirador_disparando_320x64.png`, `tanque_disparando_640x64.png`, `guardias/`.
  - `assets/level3_present/`: `mapa_interior_nasa_6400x704.png`, `mapa_luna_2000x704.png`, `cohete_artemis_despegando_320x128.png`, `agentes_nasa_*`, `extraterrestre_*`, `files.zip`.
  - `assets/futuro/`: fondos postapocalíptico/desierto/Venezuela futurista, `infectado_*`, `machetero_*`, `robot_*`, `soldado_futurista_*`, `chavezneitor_de_mierda/`.
  - `assets/mejoras/`: 8 iconos PNG de mejoras de salud y habilidades.
  - `assets/personaje_principal_presente/`: `caminando.png`, `perso.png`.
  - `assets/states/`: fondos de menú, selector de niveles y sala del tiempo (`mapa_sala_del_tiempo_6400x704.png` y `.gif`).
  - `assets/villano/`: `v_caminando.png`, `ataque_v.png`, `saltando.png`, `muerete_de_villano.png`.
  - `assets/historia/`: paneles de `historia_zaifractur/` y `finales_alternativos/` (`final_bueno/` y `final_malo/`, versiones `con_texto/` y `sin_texto/`, más `.zip`).
  - `assets/sound/music/`: música WAV para menú, lobby, tienda, introducción, créditos, jefe final y niveles.
  - `assets/sound/effect/`: efectos `shoot.mp3`, `lasershoot.mp3`, `meditkit.mp3`, `pausa.mp3`, `damage.mp3`, `jump.wav`, `maduro.mpeg`, `coin.wav`, `explosion.wav` y `cash.wav`.
  - `assets/rpg.mp4`.

---

## 3. Cómo Está Implementado Cada Subsistema

### 3.1 Bucle Principal, Pila de Estados y Progresión
- **`Game`** administra una ventana fullscreen (`sf::State::Fullscreen`, 60 FPS) y una pila `Designar::DynStack<std::shared_ptr<State>>`. En cada iteración de `run()`, solo `states.top()` recibe eventos, `update(dt)` y `draw()`.
- Para evitar destruir estados en uso durante callbacks, usa `pendingTransition` (ejecutado al final de la iteración) y delega el efecto iris a `IrisTransition`, que ejecuta el callback al cerrarse.
- **`LevelTree`** modela la campaña mediante `Designar::MTreeNode<LevelInfo>`:
  - Un nodo raíz `Lobby`.
  - Tres ramas hijas `Era` (`Past`, `Present`, `Future`). Cada una encadena linealmente `Level 1 -> Level 2 -> MiniBoss`.
  - Un nodo separado `FinalBoss`, accesible solo cuando los 3 mini-jefes han sido completados. Los fragmentos son un estado propio de `Game`, porque un miniboss puede completarse sin recogerlos.
  - Cada nodo almacena un `LevelStateFactory` registrado por `registerLevelStateFactories()`.
- `LevelTree` conserva el progreso; `Game` decide si una era, nivel o jefe puede iniciarse (incluido el desbloqueo global). `LobbyState` y `LevelSelectionMenu` consultan esas mismas reglas para mostrar y permitir las opciones.
- **Trucos**:
  - `PAJAYU` (capturado por `Game::processCheatEvent`): desbloquea todos los niveles (`unlockAllLevels = true`) y otorga `50000` monedas y `50000` de vida máxima al jugador.
  - `YUJAIZA` (capturado por `LevelState::processLevelCheatEvent`): fija la vida del jugador a `0`.

### 3.2 Flujo de Estados
```text
Menu ─┬─► VideoIntroState (Intro) ─► Game::startNewGame() ─► LobbyState
      ├─► SaveSlotState (Load) ────► Game::loadGameFromSlot() ┘
      └─► SettingsState ───────────► SaveSlotState (Delete)

LobbyState ◄──► ShopRoomState ◄──► UpgradeShopState
    │
    ├──► LevelSelectionMenu (árbol completo o enfocado en una era)
    └──► Nivel / MiniBoss / FinalBossLevel
            ├── (Esc) ──► OptionsState (Pausa)
            ├── (Fin) ──► LevelResultState (Victoria / Derrota / Guardar) ──► UpgradeShopState / Siguiente
            └── (FinalBossLevel fin) ──► VideoIntroState (GoodEnding / BadEnding) ──► CreditsState ──► Menu
```

- **`Menu`**: Fondo animado de 4 frames (`fondo_animado.png`) con 3 áreas interactivas escaladas desde `1920x1080`.
- **`VideoIntroState`**: Cinemáticas por escenas (`Intro`, `GoodEnding`, `BadEnding`) compuestas con fondos/sprites del juego y texto con efecto máquina de escribir.
- **`LobbyState`**: Sala explorable con `Player` (`WASD`) y hasta 6 puertas interactuables (`E`/`Enter`) con transición iris hacia `ShopRoomState`, cada `Era` en `LevelSelectionMenu`, el terminal de mapa completo (visible si `areAllLevelsUnlocked()`) y `FinalBoss`.
- **`LevelSelectionMenu`**: Fondo animado de 5 frames (`fondo_menu.png`) que dibuja el árbol completo o una era individual con código de colores (rosa = bloqueado, amarillo = disponible, verde = completado).
- **`ShopRoomState` y `UpgradeShopState`**: Habitación física con mostrador que abre la tienda completa de 6 pestañas (`ARMAS`, `MELEE`, `EQUIPO`, `SALUD`, `HABILIDADES`, `INVENTARIO`). Permite mejorar individualmente cada arma desbloqueada (`weapon_damage`, `fire_rate`, `magazine_capacity`, `weapon_range`) y configurar la prioridad de orden del slot de armas (`POTENCIA` vs `MUNICION`).
- **`OptionsState`, `LevelResultState`, `SaveSlotState`, `SettingsState`, `CreditsState`**: Pausa sobre el nivel, pantalla de victoria/derrota (con acceso a guardado o siguiente nivel), gestor de 3 ranuras (cargar/guardar/borrar), ajustes y créditos animados con relojes/engranajes/péndulos.

### 3.3 Entidades, Jugador y Managers
- **`Entity`**: Gestiona identidad, estadísticas base, carga desde JSON (`loadFromJson`) y un diccionario de fuentes de textura por clip (`animationSources` / `animationTextures`) para intercambiar spritesheets automáticamente según la animación activa (`idle`, `walk`, `attack`, `fire`, `die`, etc.).
- **`Player`** (hereda de `Entity`):
  - Carga `data/heroe.json` y configura clips de movimiento, tapabocas, ataque y muerte.
  - Entrada: `WASD` (movimiento normalizado), `Y` (ataque básico si no hay melee seleccionada), `Space` (ataque con melee seleccionada), `1`–`4` (cambio de slot de inventario), `F` (usar botiquín).
  - El arma de fuego equipada usa un desplazamiento visual común en todos los niveles; los impactos de ataques cuerpo a cuerpo notifican al `AudioManager`.
  - Es dueño de `PlayerStatusEffectSystem`, que actualiza el sangrado, aplica su daño periódico y lo elimina al usar un botiquín; `CombatHudRenderer` dibuja su indicador.
  - Balance: el daño cuerpo a cuerpo y de las armas de fuego se ajusta junto con una reducción del 30% en precios de tienda; la pistola cuesta 15 y la mejora de daño de arma añade +4 por nivel. `applyShopUpgrades` también modifica `maxHp` (+25/nivel), `attackCooldown` (`* 0.9^nivel`), velocidad, resistencias, duración de habilidades y escudo temporal.
  - Protección: `setHp` aplica primero la reducción del equipo defensivo en slot 3 (`DefensiveEquipmentItem`), luego absorbe con `temporaryShieldPoints` y finalmente aplica `damageResistance`.
- **`Animation`**: Maneja clips (`AnimationClip`) en `Designar::DynArray` sobre un `sf::Sprite*`, fijando el origen abajo-centro `{w/2, h}` y volteando `scale.x` para la orientación.
- **`AudioManager`**: Almacena música (`sf::Music`) y efectos (`sf::SoundBuffer`) en `Designar::HashMap` (`SeparateChainingHashTable`) y limpia efectos terminados en `update()`. `Game` registra las pistas WAV desde `assets/sound/music/` y los efectos `shoot`, `lasershoot`, `medkit`, `pausa`, `damage`, `jump`, `maduro`, `coin`, `explosion` y `cash` desde `assets/sound/effect/`. `shoot.mp3` acompaña los disparos normales; `lasershoot.mp3`, los disparos de robots y del alien; `damage.mp3`, los impactos de balas y los ataques cuerpo a cuerpo del jugador contra entidades, y las balas enemigas contra el jugador; `jump.wav`, los clics sobre botones y controles de volumen del menú y las opciones; `maduro.mpeg`, la activación del encuentro con Maduro en el segundo nivel del presente; `meditkit.mp3`, el uso de botiquines; `pausa.mp3`, la pausa en un nivel; `coin.wav`, la recogida de monedas; `explosion.wav`, las explosiones; y `cash.wav`, las compras exitosas de la tienda. La música se selecciona en cada nivel; el lobby también suena en el selector del árbol y `tienda.wav` en la sala y el menú de compras. Futuro 1 usa `futuro1.wav` y Futuro 3 `futuro3.wav`; la introducción y el final malo usan `intro.wav`, mientras el final bueno y los créditos usan `creditos.wav`. La misma pista no se reinicia al conservarla entre estados.
- **`SaveManager`**: Gestiona `saves/slot1.json`..`slot3.json`.
  - `GameSaveAdapter` traduce el progreso de `LevelTree`, los fragmentos y los datos de tienda a `SaveData`; `SaveManager` persiste los campos activos, no el estado instantáneo del jugador (vida, posición o inventario). Los guardados antiguos sin `gemFragments` reconstruyen esa información desde sus nodos miniboss. En `SettingsState`, los deslizadores de efectos y música actualizan el volumen global del `AudioManager` y muestran su porcentaje actual.

### 3.4 Inventario e Ítems (`include/item/`)
- **`Item`**: Base abstracta con flotación senoidal en suelo, atracción radial al jugador, dibujo en mundo, en mano (`drawHeld`) y en HUD (`drawInventoryIcon`).
- **`Inventory`**:
  - La propiedad (`std::unique_ptr<Item>`) reside en un `std::vector`, mientras que los **4 slots** visibles usan max-heaps (`Designar::DynHeap<Item*, ItemPriorityComparator>`):
    - **Slot 0**: Armas de fuego (`Weapon`), ordenadas por daño o munición según `WeaponInventoryOrder`.
    - **Slot 1**: Botiquines (`Medkit`), con curación aleatoria entre `20` y `100` HP (y gráfico procedural de respaldo).
    - **Slot 2**: Armas cuerpo a cuerpo (`BoneItem`, `KnifeItem`, `SwordItem`, `AxeItem`, iconos `32x16` generados proceduralmente), ordenadas por daño; `StaminaPotion` también puede ocupar este slot con menor prioridad.
    - **Slot 3**: Equipo defensivo (`DefensiveEquipmentItem`: escudos de madera/metal y armadura con proteccion uniforme entre eras, iconos `16x16` procedurales; `MaskItem` para el virus de Presente 1, con prioridad maxima solo en ese nivel).
  - `GrayPotion`, `OrangePotion` y `CoinItem` no se insertan en esos 4 heaps.
- **`InventoryHud`**: Renderiza las 4 casillas centradas abajo con numeración de 7 segmentos y barra de durabilidad coloreada para el equipo defensivo y las armas melee.
- Las armas melee duran `100` puntos y pierden `5` por golpe acertado; `Inventory` las prioriza por daño y retira cada arma al agotarse para que pase la siguiente.
- **`ItemFactory`**: Crea instancias de `Weapon` y de las 4 subclases de `MeleeWeaponItem`.

### 3.5 Enemigos, IA y Rol de los JSON (`include/enemies/`, `data/`)
- **`BehaviorTree`**: Implementa `Selector` (OR), `Sequence` (AND), `Inverter`, `ConditionNode` y `ActionNode` evaluando un `BTContext`.
- **`Enemy`**: Base común sobre `Entity` con árbol por defecto (Muerte -> Ataque -> Persecución -> Patrullaje -> Reposo) y daño melee aplicado mediante `Player::attackTarget()`.
- **`EnemyFactory`**: Registra 13 identificadores creables por cadena (`soldier`, `cientifico1`, `serpiente_murcielago`, `robot`, `mordedor`, `machetero`, `caveman_melee`, `caveman_spear`, `dinosaur`, `knight`, `future_soldier`, `chavezneitor`, `final_boss`).
- **Rol de `data/*.json`**: Definen `id`, `name`, `speed`, `frameWidth`/`frameHeight` y animaciones cargadas por `Entity::loadFromJson`. En la mayoría de enemigos basados en `Enemy`, las estadísticas de combate efectivas (rangos, daño, cooldown, EXP, e incluso `maxHp` en algunos casos) se asignan o sobrescriben en C++ desde `GameConfig`. Las excepciones son `dragon_medieval.json` y `knight.json`, que parametrizan desde JSON todas sus fases, ataques y posiciones de aparición.
- **Comportamientos por era**:
  - **Era 1**: `Soldier` (escuadrones divididos en flanqueadores y tiradores a distancia con línea de visión), `Caveman` (`Melee` con frenesí/embestida y `Spear` con lanzas horizontales), `Dinosaur` (huye temporalmente al recibir daño), `Knight` (máquina de estados de combo y esquiva sin `BehaviorTree`), y `Dragon` (jefe de 3 fases sin `BehaviorTree`: pisotón, vuelo con lluvia de fuego y mordida, aliento con quemadura).
  - **Era 2**: `Scientist` (escuadrones como `Soldier`, cambia dinámicamente de textura al disparar), `Serpent` (carga perezosa de animación de muerte), `PresentGuard` (3 roles: emboscada melee, anillo escudo y perseguidor a distancia), `Tank` (hereda de `Enemy`, blindado frente a balas y vulnerable a bombas/cohetes, dispara proyectiles parabólicos), y `MaduroBoss` (protegido por anillo de guardias, pide refuerzos y huye en cinemática al llegar a 0 HP).
  - **Era 3**: `Robot` (melee cercano y disparo láser alineado con línea de visión), `Infected` (`Biter` inflige sangrado; `Machete` entra en frenesí y embiste), y `Chavezneitor` (2 fases, ráfagas, invocación de esbirros con estado `exposed` x1.6 de daño y ataques orbitales).
  - **Jefe Final**: `FinalBoss` (`El Innombrable`, 3 fases, teletransporte, rayos `LightningBeamEffect`, abanicos de orbes `EnergyOrb`, portales multi-era y escudo temporal).

### 3.6 Niveles (`include/levels/`, `src/levels/`)
**`LevelState`** implementa el bucle común de nivel bajo el patrón *Template Method* (`update`, `handleEvent` y `draw` son `final`):
- Coordina la progresión y los sistemas comunes del jugador. `LevelSceneSystem` gestiona fondo, límites, cámara y seguimiento del jugador. `LevelEncounterSystem` administra estados, triggers y bloqueo genérico de arenas, invocando el callback de spawn de cada nivel; los directores por nivel conservan la definición y preparación de encuentros. `LevelRewardSystem` gestiona monedas del mundo, recogidas, avisos temporales y reglas de drops; `LevelHudRenderer` dibuja el contador y avisos numéricos compartidos. `PlayerDamageFlash` detecta la pérdida de vida durante la actualización de cualquier nivel y dibuja el destello de pantalla compartido. `EraGemCinematicSystem` gestiona el fragmento y las fases de la cinemática; `EraGemRenderer` dibuja el fragmento y los visuales de gema reutilizables; `EraGemCinematicRenderer` dibuja la cinemática, el portal y sus overlays a partir de `EraGemRenderState`. `LevelState` conecta los componentes y procesa la progresión del juego y la transición al jefe final.

| Era | Nivel | Clase | Mecánicas principales |
| :--- | :--- | :--- | :--- |
| **Pasado** | Nivel 1 | `Level1` | 3 arenas de `Soldier`, sueltos, artillería que deja cráteres en llamas, minijefe con refuerzos. |
| **Pasado** | Nivel 2 | `PastLevel2` | 3 arenas + sueltos de `Caveman` y oleada de `Dinosaur`, hoguera dañina y neblina. |
| **Pasado** | Mini-Jefe | `PastLevel3` | Combate contra `Dragon` y refuerzos de `Knight`; suelta fragmento de gema del Pasado. |
| **Presente** | Nivel 1 | `Level2` | 2 oleadas de `Scientist` + `Serpent`, tubos de virus dañinos, `MaskItem` y pociones gris/naranja (`G`). |
| **Presente** | Nivel 2 | `Level2Present` | Configuración en `GameConfig::PresentLevel2`; `LevelEncounter` activa la emboscada inicial; `PresentLevel2Hud` compone el HUD usando `CombatHudRenderer`; `EnemyEncounterManager` actualiza al `MaduroBoss` como enemigo boss y al Sniper/guardias como enemigos sueltos; los directores coordinan las formaciones del jefe y etapas de `Tank`. |
| **Presente** | Mini-Jefe | `Level3Present` | 3 fases de mapa (`Earth` -> `RocketLaunch` -> `Moon` con `setBackground`): `WorldCollisionSystem` resuelve los límites y el movimiento en ambos mapas; `PlayerWeaponSystem` gestiona el arma y proyectiles del jugador; guardias con rayos, despegue del cohete Artemis y burbujas ácidas; `EnemyEncounterManager` actualiza guardias y aliens como enemigos sueltos, además de gestionar `AlienBoss : Enemy` y sus fases; `CombatHudRenderer` dibuja la vida, munición y barra del jefe; los proyectiles enemigos usan `PresentLevel2ProjectileSystem`; suelta fragmento del Presente. |
| **Futuro** | Nivel 1 | `FutureLevel1` | `FutureLevel1EncounterDirector` define y crea las oleadas de las 3 arenas de `Robot` usando `EnemyEncounterManager`; `WorldCollisionSystem` resuelve el movimiento de jugador y enemigos contra vehículos y límites de arena; `PlayerWeaponSystem` gestiona el arma y proyectiles del jugador; `WorldItemManager` maneja la recolección del arma inicial; HUD y respiraderos radiactivos. |
| **Futuro** | Nivel 2 | `FutureLevel2` | `FutureLevel2EncounterDirector` define las 3 arenas y configura las entradas de `Infected` mediante `EnemyEncounterManager`; el manager los actualiza y retira y completa las oleadas; `WorldCollisionSystem` resuelve el movimiento contra vehículos y límites de arena; `WorldItemManager` maneja el arma inicial; `PlayerWeaponSystem` gestiona disparo, munición, proyectiles y arma equipada; `CombatHudRenderer` dibuja las barras de vida, munición y el indicador de sangrado; `PlayerStatusEffectSystem` aplica al jugador el sangrado de los `Infected`; `GiantWorm` administra el ciclo, daño y dibujo de cada gusano; `ExplosiveBarrel` administra su estado, impactos, daño en área y reacciones en cadena. |
| **Futuro** | Mini-Jefe | `FutureMiniBoss` | `FutureMiniBossEncounterDirector` define y prepara las 3 oleadas mixtas y los refuerzos, y prepara el spawn de `Chavezneitor`; `EnemyEncounterManager` actualiza y retira los enemigos de las oleadas/refuerzos; `ChavezneitorReinforcement` coordina la entrada, combate y cinemática de derrota del jefe; `FutureMiniBossOrbitalStrikeSystem` crea, actualiza, daña y dibuja los ataques orbitales; `FutureMiniBossEffects` gestiona explosiones y destellos; `FutureMiniBossHudRenderer` dibuja el HUD especial del jefe y `CombatHudRenderer` los elementos comunes; `FutureMiniBoss` conecta los sistemas y gestiona la recompensa; `WorldItemManager` gestiona el arma inicial; `PlayerWeaponSystem` gestiona disparo, munición, proyectiles y arma equipada; suelta fragmento del Futuro. |
| **Clímax** | Jefe Final | `FinalBossLevel` | `FinalBossEncounterDirector` define el encuentro, configura al jefe y prepara esbirros/portales de cada fase; `FinalBossEncounterFlow` gestiona intro, invulnerabilidad y cinemática de derrota; `EnemyEncounterManager` actualiza y retira los esbirros/refuerzos y procesa recompensas/escudo; `FinalBossEffects` gestiona portales, pulsos de escudo, explosiones y destellos; `WorldCollisionSystem` resuelve jugador y enemigos contra límites y arena; `PlayerWeaponSystem` gestiona disparo, munición, proyectiles y arma equipada; `WorldItemManager` gestiona el arma inicial; `FinalBossHudRenderer` dibuja el HUD especial reutilizando barras y paneles de `CombatHudRenderer`; el nivel conserva la coordinación del jefe, ataques y desenlace `GoodEnding`/`BadEnding` y `CreditsState`. |

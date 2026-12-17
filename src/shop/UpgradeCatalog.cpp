#include "include/shop/UpgradeCatalog.hpp"
#include "include/GameConfig.hpp"

#include <string>

namespace shop
{
const ShopUpgradeCatalog& getUpgradeCatalog()
{
    static const ShopUpgradeCatalog catalog = []()
    {
        const std::string machineGunImage =
            "assets/armas/arma_ametralladora.png";
        ShopUpgradeCatalog catalogData = {
            {
                ShopUpgradeIds::Weapons,
                {
                    {
                        ShopUpgradeIds::Pistol,
                        {
                            "PISTOLA",
                            "ARMA LIGERA DE CORTO ALCANCE",
                            "assets/armas/arma_pistola.png",
                            20, 0, 1, true, 15.f, 12, 0.35f, 0.9f, 256, 160, 0.3f
                        }
                    },
                    {
                        ShopUpgradeIds::Rifle,
                        {
                            "RIFLE",
                            "ARMA PRECISA DE LARGO ALCANCE",
                            "assets/armas/arma_rifle.png",
                            35, 0, 1, true, 32.f, 30, 0.3f, 1.4f, 480, 144, 0.18f
                        }
                    },
                    {
                        ShopUpgradeIds::Shotgun,
                        {
                            "ESCOPETA",
                            "ALTO DANO A CORTA DISTANCIA",
                            "assets/armas/arma_escopeta.png",
                            40, 0, 1, true, 50.f, 8, 0.75f, 0.7f, 496, 128, 0.2f
                        }
                    },
                    {
                        ShopUpgradeIds::MachineGun,
                        {
                            "AMETRALLADORA",
                            "ALTA CADENCIA Y GRAN CARGADOR",
                            machineGunImage,
                            50, 0, 1, true, 18.f, 45, 0.12f, 1.f, 480, 208, 0.18f
                        }
                    },
                    {
                        ShopUpgradeIds::WeaponDamage,
                        {
                            "DANO DEL ARMA",
                            "AUMENTA EL DANO EN 5",
                            machineGunImage,
                            12, 8, 5
                        }
                    },
                    {
                        ShopUpgradeIds::FireRate,
                        {
                            "VELOCIDAD DE DISPARO",
                            "DISPARA UN 10 POR CIENTO MAS RAPIDO",
                            machineGunImage,
                            15, 10, 5
                        }
                    },
                    {
                        ShopUpgradeIds::MagazineCapacity,
                        {
                            "CAPACIDAD DE MUNICION",
                            "ANADIR 5 BALAS AL CARGADOR",
                            machineGunImage,
                            10, 7, 5
                        }
                    },
                    {
                        ShopUpgradeIds::WeaponRange,
                        {
                            "ALCANCE Y DURACION",
                            "AUMENTA 15 POR CIENTO EL ALCANCE Y TIEMPO DEL PROYECTIL",
                            machineGunImage,
                            10, 7, 5
                        }
                    }
                }
            },
            {
                ShopUpgradeIds::MeleeWeapons,
                {
                    {
                        ShopUpgradeIds::Bone,
                        {
                            "HUESO",
                            "ARMA PREHISTORICA DE GRAN ALCANCE",
                            "",
                            18, 0, 1, false, 0.f, 0, 0.f, 1.f, 32, 16, 2.f,
                            true, 55, 105.f, MeleeEraAffinity::Past, 50
                        }
                    },
                    {
                        ShopUpgradeIds::Knife,
                        {
                            "CUCHILLO",
                            "ARMA RAPIDA, POTENCIADA EN LA ERA PRESENTE",
                            "",
                            25, 0, 1, false, 0.f, 0, 0.f, 1.f, 32, 16, 2.f,
                            true, 42, 90.f, MeleeEraAffinity::Present, 50
                        }
                    },
                    {
                        ShopUpgradeIds::Sword,
                        {
                            "ESPADA",
                            "ARMA EQUILIBRADA, POTENCIADA EN LA ERA PRESENTE",
                            "",
                            32, 0, 1, false, 0.f, 0, 0.f, 1.f, 32, 16, 2.f,
                            true, 72, 110.f, MeleeEraAffinity::Present, 50
                        }
                    },
                    {
                        ShopUpgradeIds::Axe,
                        {
                            "HACHA",
                            "ARMA PESADA DE GRAN DANO, POTENCIADA EN EL FUTURO",
                            "",
                            38, 0, 1, false, 0.f, 0, 0.f, 1.f, 32, 16, 2.f,
                            true, 85, 92.f, MeleeEraAffinity::Future, 50
                        }
                    }
                }
            },
            {
                ShopUpgradeIds::Equipment,
                {
                    {
                        ShopUpgradeIds::WoodShield,
                        {
                            "ESCUDO DE MADERA",
                            "LIGERO Y EFECTIVO EN LA PREHISTORIA; MAS DEBIL EN EL PRESENTE",
                            "",
                            24, 0, 1, false, 0.f, 0, 0.f, 1.f, 16, 16, 2.f,
                            false, 0, 0.f, MeleeEraAffinity::Past, 50,
                            ShopEquipmentKind::WoodShield, 120.f, 0.25f, 0.5f,
                            EquipmentEra::Past, 2
                        }
                    },
                    {
                        ShopUpgradeIds::MetalShield,
                        {
                            "ESCUDO DE METAL",
                            "PROTECCION RESISTENTE, CON AFINIDAD AL NIVEL MEDIEVAL",
                            "",
                            55, 0, 1, false, 0.f, 0, 0.f, 1.f, 16, 16, 2.f,
                            false, 0, 0.f, MeleeEraAffinity::Past, 50,
                            ShopEquipmentKind::MetalShield, 220.f, 0.45f, 0.5f,
                            EquipmentEra::Past, 3
                        }
                    },
                    {
                        ShopUpgradeIds::Mask,
                        {
                            "TAPABOCAS",
                            "BLOQUEA LOS TUBOS DE VIRUS DEL PRIMER NIVEL PRESENTE",
                            GameConfig::Level2::TapabocasImagePath,
                            20, 0, 1, false, 0.f, 0, 0.f, 1.f, 20, 20, 1.f,
                            false, 0, 0.f, MeleeEraAffinity::Present, 50,
                            ShopEquipmentKind::Mask, 100.f, 0.f, 1.f,
                            EquipmentEra::Present, 1
                        }
                    },
                    {
                        ShopUpgradeIds::Armor,
                        {
                            "ARMADURA",
                            "PROTECCION GENERAL, REFORZADA PARA LA GUERRA DEL PASADO 1",
                            "",
                            40, 0, 1, false, 0.f, 0, 0.f, 1.f, 16, 16, 2.f,
                            false, 0, 0.f, MeleeEraAffinity::Past, 50,
                            ShopEquipmentKind::Armor, 180.f, 0.3f, 0.4f,
                            EquipmentEra::Past, 1
                        }
                    }
                }
            },
            {
                ShopUpgradeIds::Health,
                {
                    {
                        ShopUpgradeIds::MaximumHealth,
                        {
                            "VIDA MAXIMA",
                            "ANADIR 25 PUNTOS DE VIDA",
                            "assets/mejoras/mejora_vida_maxima.png",
                            15, 10, 5
                        }
                    },
                    {
                        ShopUpgradeIds::Medkit,
                        {
                            "COMPRAR BOTIQUIN",
                            "RECUPERA ENTRE 20 Y 100 PUNTOS DE VIDA",
                            "assets/mejoras/mejora_recuperar_salud.png",
                            GameConfig::Medkit::ShopPrice, 0, 1
                        }
                    },
                    {
                        ShopUpgradeIds::DamageResistance,
                        {
                            "RESISTENCIA AL DANO",
                            "REDUCE EL DANO RECIBIDO EN 5 POR CIENTO",
                            "assets/mejoras/mejora_resistencia_dano.png",
                            15, 10, 5
                        }
                    },
                    {
                        ShopUpgradeIds::TemporaryShield,
                        {
                            "PROTECCION TEMPORAL",
                            "ANADIR 20 PUNTOS DE ESCUDO",
                            "assets/mejoras/mejora_proteccion_temporal.png",
                            12, 8, 5
                        }
                    }
                }
            },
            {
                ShopUpgradeIds::Skills,
                {
                    {
                        ShopUpgradeIds::MovementSpeed,
                        {
                            "VELOCIDAD DE MOVIMIENTO",
                            "AUMENTA LA VELOCIDAD EN 10 POR CIENTO",
                            "assets/mejoras/mejora_velocidad_movimiento.png",
                            12, 8, 5
                        }
                    },
                    {
                        ShopUpgradeIds::AttackCooldown,
                        {
                            "RECUPERACION DE ATAQUE",
                            "REDUCE EL TIEMPO ENTRE ATAQUES",
                            "assets/mejoras/mejora_reducir_recarga_ataques.png",
                            15, 10, 5
                        }
                    },
                    {
                        ShopUpgradeIds::SpecialDuration,
                        {
                            "DURACION DE HABILIDADES",
                            "AUMENTA SU DURACION EN 15 POR CIENTO",
                            "assets/mejoras/mejora_duracion_habilidades.png",
                            12, 8, 5
                        }
                    },
                    {
                        ShopUpgradeIds::HazardResistance,
                        {
                            "PELIGROS AMBIENTALES",
                            "REDUCE EL DANO AMBIENTAL EN 8 POR CIENTO",
                            "assets/mejoras/mejora_resistencia_peligros.png",
                            15, 10, 5
                        }
                    }
                }
            }
        };

        catalogData.at(ShopUpgradeIds::MeleeWeapons)
            .at(ShopUpgradeIds::Sword)
            .meleeHasPastAffinity = true;
        return catalogData;
    }();

    return catalog;
}
}

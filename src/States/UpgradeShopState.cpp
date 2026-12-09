#include "States/UpgradeShopState.hpp"
#include "Game.hpp"
#include "GameConfig.hpp"
#include "levels/LevelState.hpp"
#include "item/BoneItem.hpp"
#include "item/DefensiveEquipmentItem.hpp"
#include "item/KnifeItem.hpp"
#include "item/Weapon.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <cmath>

namespace
{
const std::unordered_map<char, std::array<std::uint8_t, 7>>& getPixelGlyphs()
{
    static const std::unordered_map<char, std::array<std::uint8_t, 7>> glyphs{
        {'A', {14, 17, 17, 31, 17, 17, 17}},
        {'B', {30, 17, 17, 30, 17, 17, 30}},
        {'C', {14, 17, 16, 16, 16, 17, 14}},
        {'D', {30, 17, 17, 17, 17, 17, 30}},
        {'E', {31, 16, 16, 30, 16, 16, 31}},
        {'F', {31, 16, 16, 30, 16, 16, 16}},
        {'G', {14, 17, 16, 23, 17, 17, 15}},
        {'H', {17, 17, 17, 31, 17, 17, 17}},
        {'I', {14, 4, 4, 4, 4, 4, 14}},
        {'J', {7, 2, 2, 2, 18, 18, 12}},
        {'K', {17, 18, 20, 24, 20, 18, 17}},
        {'L', {16, 16, 16, 16, 16, 16, 31}},
        {'M', {17, 27, 21, 21, 17, 17, 17}},
        {'N', {17, 25, 21, 19, 17, 17, 17}},
        {'O', {14, 17, 17, 17, 17, 17, 14}},
        {'P', {30, 17, 17, 30, 16, 16, 16}},
        {'Q', {14, 17, 17, 17, 21, 18, 13}},
        {'R', {30, 17, 17, 30, 20, 18, 17}},
        {'S', {15, 16, 16, 14, 1, 1, 30}},
        {'T', {31, 4, 4, 4, 4, 4, 4}},
        {'U', {17, 17, 17, 17, 17, 17, 14}},
        {'V', {17, 17, 17, 17, 17, 10, 4}},
        {'W', {17, 17, 17, 21, 21, 21, 10}},
        {'X', {17, 17, 10, 4, 10, 17, 17}},
        {'Y', {17, 17, 10, 4, 4, 4, 4}},
        {'Z', {31, 1, 2, 4, 8, 16, 31}},
        {'0', {14, 17, 19, 21, 25, 17, 14}},
        {'1', {4, 12, 4, 4, 4, 4, 14}},
        {'2', {14, 17, 1, 2, 4, 8, 31}},
        {'3', {30, 1, 1, 14, 1, 1, 30}},
        {'4', {2, 6, 10, 18, 31, 2, 2}},
        {'5', {31, 16, 16, 30, 1, 1, 30}},
        {'6', {14, 16, 16, 30, 17, 17, 14}},
        {'7', {31, 1, 2, 4, 8, 8, 8}},
        {'8', {14, 17, 17, 14, 17, 17, 14}},
        {'9', {14, 17, 17, 15, 1, 1, 14}},
        {' ', {0, 0, 0, 0, 0, 0, 0}},
        {':', {0, 4, 4, 0, 4, 4, 0}},
        {'-', {0, 0, 0, 31, 0, 0, 0}},
        {'+', {0, 4, 4, 31, 4, 4, 0}},
        {'.', {0, 0, 0, 0, 0, 12, 12}},
        {'%', {17, 2, 4, 8, 17, 0, 0}},
        {'/', {1, 2, 2, 4, 8, 8, 16}},
        {'>', {16, 8, 4, 2, 4, 8, 16}}
    };
    return glyphs;
}

sf::Color colorFor(bool active)
{
    return active ? sf::Color(235, 190, 75) : sf::Color(145, 155, 170);
}

std::string formatSeconds(float seconds)
{
    std::ostringstream output;
    output << std::fixed << std::setprecision(2) << seconds;
    return output.str();
}
}

UpgradeShopState::UpgradeShopState(
    sf::RenderWindow* window,
    Game* game,
    LevelState& backgroundLevel)
    : UpgradeShopState(
          window,
          game,
          static_cast<State&>(backgroundLevel),
          &backgroundLevel)
{
}

UpgradeShopState::UpgradeShopState(
    sf::RenderWindow* window,
    Game* game,
    State& backgroundState,
    LevelState* activeLevel)
    : State(window, game),
      backgroundState(backgroundState),
      activeLevel(activeLevel),
      panel({100.f, 100.f})
{
    for (const auto& category : game->getShopUpgradeCatalog())
    {
        for (const auto& upgrade : category.second)
        {
            const std::string& imagePath = upgrade.second.imagePath;
            if (imagePath.empty() || iconTextures.find(imagePath) != iconTextures.end())
            {
                continue;
            }

            auto texture = std::make_unique<sf::Texture>();
            if (!texture->loadFromFile(imagePath))
            {
                throw std::runtime_error(
                    "No se pudo cargar la imagen del inventario: " + imagePath);
            }
            texture->setSmooth(false);
            iconTextures.emplace(imagePath, std::move(texture));
        }
    }
    itemIcons.emplace(ShopUpgradeIds::Bone, std::make_unique<BoneItem>());
    itemIcons.emplace(ShopUpgradeIds::Knife, std::make_unique<KnifeItem>());
    for (const auto& entry :
         game->getShopUpgradeCatalog().at(ShopUpgradeIds::Equipment))
    {
        itemIcons.emplace(
            entry.first,
            createDefensiveEquipmentItem(entry.first, entry.second));
    }
    updateLayout();
}

void UpgradeShopState::updateLayout()
{
    const sf::Vector2u windowSize = window->getSize();
    const float availableWidth =
        std::max(1.f, static_cast<float>(windowSize.x) - 24.f);
    const float availableHeight =
        std::max(1.f, static_cast<float>(windowSize.y) - 24.f);
    const float width = std::min(1160.f, availableWidth);
    const float height = std::min(760.f, availableHeight);
    interfaceScale = std::min(width / 1160.f, height / 760.f);
    const float left = (static_cast<float>(windowSize.x) - width) / 2.f;
    const float top = (static_cast<float>(windowSize.y) - height) / 2.f;
    panel.setSize({width, height});
    panel.setPosition({left, top});
    panel.setFillColor(sf::Color(22, 26, 36, 248));
    panel.setOutlineColor(sf::Color(190, 150, 65));
    panel.setOutlineThickness(4.f);

    const float margin = std::max(12.f, 40.f * interfaceScale);
    const float gap = 14.f * interfaceScale;
    const float tabWidth =
        (width - 2.f * margin -
         static_cast<float>(categoryButtons.size() - 1) * gap) /
        static_cast<float>(categoryButtons.size());
    for (std::size_t index = 0; index < categoryButtons.size(); ++index)
    {
        categoryButtons[index].setSize({tabWidth, 58.f * interfaceScale});
        categoryButtons[index].setPosition({
            left + margin + static_cast<float>(index) * (tabWidth + gap),
            top + 104.f * interfaceScale
        });
    }

    const float contentTop = top + 174.f * interfaceScale;
    const float footerTop = top + height - 102.f * interfaceScale;
    const float contentHeight = std::max(
        36.f,
        footerTop - contentTop - 14.f * interfaceScale);
    const float footerButtonWidth =
        (width - 2.f * margin - 2.f * gap) / 3.f;
    buyButton.setSize({footerButtonWidth, 60.f * interfaceScale});
    buyButton.setPosition({left + margin, footerTop});
    swapButton.setSize({footerButtonWidth, 60.f * interfaceScale});
    swapButton.setPosition({
        left + margin + footerButtonWidth + gap,
        footerTop
    });
    continueButton.setSize({footerButtonWidth, 60.f * interfaceScale});
    continueButton.setPosition({
        left + margin + 2.f * (footerButtonWidth + gap),
        footerTop
    });

    if (viewingInventory)
    {
        itemRows.clear();
        detailsBounds = sf::FloatRect(
            {left + margin, contentTop},
            {width - 2.f * margin, contentHeight});
        return;
    }

    const float listWidth = width * 0.43f;
    const std::vector<std::string>& visibleUpgradeIds =
        getVisibleUpgradeIds();
    const float rowHeight = std::min(
        72.f * interfaceScale,
        contentHeight / static_cast<float>(visibleUpgradeIds.size()));
    itemRows.resize(visibleUpgradeIds.size());
    for (std::size_t index = 0; index < itemRows.size(); ++index)
    {
        itemRows[index].setSize({
            listWidth,
            std::max(12.f, rowHeight - 8.f * interfaceScale)
        });
        itemRows[index].setPosition({
            left + margin,
            contentTop + static_cast<float>(index) * rowHeight
        });
    }

    const float detailsLeft = left + listWidth + margin * 1.7f;
    const float detailsWidth = width - listWidth - margin * 2.7f;
    detailsBounds = sf::FloatRect(
        {detailsLeft, contentTop},
        {detailsWidth, contentHeight});

    weaponBackButton.setSize({
        160.f * interfaceScale,
        36.f * interfaceScale
    });
    weaponBackButton.setPosition({
        left + margin,
        top + 28.f * interfaceScale
    });
}

void UpgradeShopState::update(float)
{
    const sf::Vector2i mouse = sf::Mouse::getPosition(*window);
    const sf::Vector2f position(
        static_cast<float>(mouse.x),
        static_cast<float>(mouse.y));
    const int category = getHoveredCategory(position);
    if (category >= 0)
    {
        selectCategory(category);
    }
    const int item = getHoveredItem(position);
    if (item >= 0)
    {
        selectedItem = item;
    }
}

void UpgradeShopState::handleEvent(sf::Event& event)
{
    if (event.is<sf::Event::Resized>())
    {
        updateLayout();
        return;
    }

    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Num1)
        {
            selectCategory(0);
            return;
        }
        if (key->code == sf::Keyboard::Key::Num2)
        {
            selectCategory(1);
            return;
        }
        if (key->code == sf::Keyboard::Key::Num3)
        {
            selectCategory(2);
            return;
        }
        if (key->code == sf::Keyboard::Key::Num4)
        {
            selectCategory(3);
            return;
        }
        if (key->code == sf::Keyboard::Key::Num5)
        {
            selectCategory(4);
            return;
        }
        if (key->code == sf::Keyboard::Key::Num6)
        {
            selectCategory(static_cast<int>(categories.size()));
            return;
        }
        if (viewingInventory &&
            (key->code == sf::Keyboard::Key::R ||
             key->code == sf::Keyboard::Key::Enter ||
             key->code == sf::Keyboard::Key::Space))
        {
            toggleWeaponOrder();
            return;
        }
        if (!viewingInventory &&
            key->code == sf::Keyboard::Key::X &&
            canSwapSelectedWeapon())
        {
            swapSelectedWeapon();
            return;
        }
        if (key->code == sf::Keyboard::Key::Up ||
            key->code == sf::Keyboard::Key::W)
        {
            if (viewingInventory)
            {
                return;
            }
            const int count = static_cast<int>(getVisibleUpgradeIds().size());
            selectedItem = (selectedItem + count - 1) % count;
            return;
        }
        if (key->code == sf::Keyboard::Key::Down ||
            key->code == sf::Keyboard::Key::S)
        {
            if (viewingInventory)
            {
                return;
            }
            selectedItem =
                (selectedItem + 1) %
                static_cast<int>(getVisibleUpgradeIds().size());
            return;
        }
        if (key->code == sf::Keyboard::Key::Enter ||
            key->code == sf::Keyboard::Key::Space)
        {
            purchaseSelectedUpgrade();
            return;
        }
        if ((key->code == sf::Keyboard::Key::Backspace &&
             viewingWeaponUpgrades) ||
            (key->code == sf::Keyboard::Key::Escape &&
             viewingWeaponUpgrades))
        {
            returnToWeaponList();
            return;
        }
        if (key->code == sf::Keyboard::Key::Backspace && viewingInventory)
        {
            viewingInventory = false;
            updateLayout();
            return;
        }
        if (key->code == sf::Keyboard::Key::Escape ||
            key->code == sf::Keyboard::Key::C)
        {
            continueToNextLevel();
            return;
        }
    }

    if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>();
        mouse != nullptr && mouse->button == sf::Mouse::Button::Left)
    {
        const sf::Vector2f position(
            static_cast<float>(mouse->position.x),
            static_cast<float>(mouse->position.y));
        if (viewingWeaponUpgrades && isHovered(weaponBackButton, position))
        {
            returnToWeaponList();
            return;
        }
        const int category = getHoveredCategory(position);
        if (category >= 0)
        {
            selectCategory(category);
            return;
        }
        const int item = getHoveredItem(position);
        if (item >= 0)
        {
            selectedItem = item;
            if (selectedCategory == 0 &&
                !viewingWeaponUpgrades &&
                game->ownsWeapon(
                    categoryUpgradeIds[0][selectedItem]))
            {
                openSelectedWeaponUpgrades();
            }
            return;
        }
        if (isHovered(buyButton, position))
        {
            if (viewingInventory)
            {
                toggleWeaponOrder();
            }
            else
            {
                purchaseSelectedUpgrade();
            }
        }
        else if (!viewingInventory &&
                 isHovered(swapButton, position) &&
                 canSwapSelectedWeapon())
        {
            swapSelectedWeapon();
        }
        else if (isHovered(continueButton, position))
        {
            continueToNextLevel();
        }
    }
}

void UpgradeShopState::draw()
{
    backgroundState.draw();
    window->setView(window->getDefaultView());
    const sf::Vector2u size = window->getSize();
    sf::RectangleShape overlay({
        static_cast<float>(size.x),
        static_cast<float>(size.y)
    });
    overlay.setFillColor(sf::Color(8, 10, 15, 205));
    window->draw(overlay);
    window->draw(panel);

    const sf::Vector2f panelPosition = panel.getPosition();
    const sf::Vector2f panelSize = panel.getSize();
    const std::string shopRootTitle = viewingInventory
        ? "INVENTARIO"
        : (activeLevel == nullptr ? "TIENDA" : "INVENTARIO");
    const std::string inventoryTitle = viewingWeaponUpgrades
        ? shopRootTitle + " > " +
          game->getShopUpgradeCatalog()
              .at(ShopUpgradeIds::Weapons)
              .at(selectedWeaponId)
              .name
        : shopRootTitle;
    drawPixelText(
        inventoryTitle,
        {
            panelPosition.x + panelSize.x * 0.5f,
            panelPosition.y + 48.f * interfaceScale
        },
        (viewingWeaponUpgrades ? 3.8f : 5.f) * interfaceScale,
        sf::Color(245, 220, 155));
    drawPixelText(
        "MONEDAS: " + std::to_string(game->getAccumulatedCoins()),
        {
            panelPosition.x + panelSize.x - 190.f * interfaceScale,
            panelPosition.y + 45.f * interfaceScale
        },
        2.5f * interfaceScale,
        sf::Color(255, 220, 100));

    for (std::size_t index = 0; index < categoryButtons.size(); ++index)
    {
        const bool active = index == categories.size()
            ? viewingInventory
            : (!viewingInventory &&
               static_cast<int>(index) == selectedCategory);
        categoryButtons[index].setFillColor(
            active ? sf::Color(62, 57, 42) : sf::Color(34, 39, 50));
        categoryButtons[index].setOutlineColor(colorFor(active));
        categoryButtons[index].setOutlineThickness(active ? 3.f : 1.f);
        window->draw(categoryButtons[index]);
        drawPixelText(
            index < categories.size()
                ? categories[index]
                : "INVENTARIO",
            categoryButtons[index].getPosition() +
                categoryButtons[index].getSize() / 2.f,
            2.2f * interfaceScale,
            active ? sf::Color::White : sf::Color(195, 202, 213));
    }

    if (viewingInventory)
    {
        sf::RectangleShape inventoryPanel({
            detailsBounds.size.x,
            detailsBounds.size.y
        });
        inventoryPanel.setPosition(detailsBounds.position);
        inventoryPanel.setFillColor(sf::Color(29, 34, 45));
        inventoryPanel.setOutlineColor(sf::Color(83, 94, 110));
        inventoryPanel.setOutlineThickness(2.f);
        window->draw(inventoryPanel);
        drawPixelText(
            "CADA POSICION MANTIENE SU PROPIA COLA DE PRIORIDAD",
            {
                detailsBounds.position.x + detailsBounds.size.x * 0.5f,
                detailsBounds.position.y + 36.f * interfaceScale
            },
            1.5f * interfaceScale,
            sf::Color(210, 216, 225));

        static constexpr std::array<const char*, 5> slotNames{
            "ARMAS", "SALUD", "POCIONES", "MELEE", "EQUIPO"
        };
        Inventory* inventory = activeLevel == nullptr
            ? nullptr
            : &activeLevel->getPlayerInventory();
        const float gap = 10.f * interfaceScale;
        const float cardWidth =
            (detailsBounds.size.x - gap * 4.f) / 5.f;
        const float cardHeight = 210.f * interfaceScale;
        const float cardTop =
            detailsBounds.position.y + 72.f * interfaceScale;

        for (std::size_t slot = 0; slot < slotNames.size(); ++slot)
        {
            const float cardLeft =
                detailsBounds.position.x +
                static_cast<float>(slot) * (cardWidth + gap);
            sf::RectangleShape card({
                cardWidth,
                cardHeight
            });
            card.setPosition({cardLeft, cardTop});
            card.setFillColor(sf::Color(22, 27, 38));
            card.setOutlineColor(sf::Color(125, 137, 153));
            card.setOutlineThickness(2.f);
            window->draw(card);

            drawPixelText(
                std::to_string(slot + 1) + " " + slotNames[slot],
                {cardLeft + cardWidth * 0.5f,
                 cardTop + 26.f * interfaceScale},
                1.4f * interfaceScale,
                sf::Color(245, 220, 155));

            std::vector<std::string> persistentItemNames;
            if (inventory == nullptr)
            {
                const ShopUpgradeCatalog& catalog =
                    game->getShopUpgradeCatalog();
                if (slot == 0)
                {
                    const auto weapons =
                        catalog.find(ShopUpgradeIds::Weapons);
                    const std::string topWeaponId =
                        game->getTopOwnedWeaponIdExcept();
                    const auto appendWeaponName =
                        [&](const std::string& weaponId)
                    {
                        if (weapons == catalog.end())
                        {
                            persistentItemNames.push_back(weaponId);
                            return;
                        }
                        const auto weapon = weapons->second.find(weaponId);
                        persistentItemNames.push_back(
                            weapon == weapons->second.end()
                                ? weaponId
                                : weapon->second.name);
                    };
                    if (!topWeaponId.empty())
                    {
                        appendWeaponName(topWeaponId);
                    }
                    for (const std::string& weaponId :
                         game->getOwnedWeaponIds())
                    {
                        if (weaponId != topWeaponId)
                        {
                            appendWeaponName(weaponId);
                        }
                    }
                }
                else if (slot == 1)
                {
                    for (const int healAmount :
                         game->getPendingMedkitHealAmounts())
                    {
                        persistentItemNames.push_back(
                            "BOTIQUIN +" + std::to_string(healAmount));
                    }
                }
                else if (slot == 3 || slot == 4)
                {
                    const std::size_t categoryIndex = slot == 3 ? 1 : 2;
                    const std::string& categoryId =
                        categories[categoryIndex];
                    const auto category = catalog.find(categoryId);
                    if (category != catalog.end())
                    {
                        for (const std::string& itemId :
                             categoryUpgradeIds[categoryIndex])
                        {
                            if (game->getShopUpgradeLevel(
                                    categoryId,
                                    itemId) == 0)
                            {
                                continue;
                            }
                            const auto item = category->second.find(itemId);
                            persistentItemNames.push_back(
                                item == category->second.end()
                                    ? itemId
                                    : item->second.name);
                        }
                    }
                }
            }

            const std::size_t itemCount = inventory == nullptr
                ? persistentItemNames.size()
                : inventory->countAt(slot);
            const Item* topItem =
                inventory == nullptr ? nullptr : inventory->get(slot);
            std::string itemName = "VACIO";

            if (topItem != nullptr)
            {
                switch (topItem->getType())
                {
                case ItemType::Weapon:
                    if (const auto* weapon =
                            dynamic_cast<const Weapon*>(topItem))
                    {
                        const auto& weapons =
                            game->getShopUpgradeCatalog().at(
                                ShopUpgradeIds::Weapons);
                        const auto definition =
                            weapons.find(weapon->getWeaponId());
                        itemName = definition == weapons.end()
                            ? weapon->getWeaponId()
                            : definition->second.name;
                    }
                    break;
                case ItemType::HealthPotion:
                    itemName = "BOTIQUIN";
                    break;
                case ItemType::StaminaPotion:
                    itemName = "ENERGIA";
                    break;
                case ItemType::GrayPotion:
                case ItemType::OrangePotion:
                    itemName = "POTION";
                    break;
                case ItemType::MeleeWeapon:
                    itemName = "ARMA MELEE";
                    break;
                case ItemType::Mask:
                    itemName = "MASCARA";
                    break;
                case ItemType::Shield:
                    if (const auto* equipment =
                            dynamic_cast<const DefensiveEquipmentItem*>(topItem))
                    {
                        itemName =
                            equipment->getEquipmentId() ==
                                    ShopUpgradeIds::WoodShield
                                ? "ESCUDO MADERA"
                                : "ESCUDO METAL";
                    }
                    break;
                case ItemType::Armor:
                    itemName = "ARMADURA";
                    break;
                case ItemType::None:
                case ItemType::Coin:
                    break;
                }
            }

            drawPixelText(
                "OBJETOS: " + std::to_string(itemCount),
                {cardLeft + cardWidth * 0.5f,
                 cardTop + 72.f * interfaceScale},
                1.25f * interfaceScale,
                sf::Color(205, 212, 224));
            drawPixelText(
                inventory == nullptr
                    ? (itemCount == 0 ? "VACIO" : persistentItemNames[0])
                    : itemName,
                {cardLeft + cardWidth * 0.5f,
                 cardTop + 112.f * interfaceScale},
                1.1f * interfaceScale,
                itemCount == 0
                    ? sf::Color(145, 155, 170)
                    : sf::Color(255, 230, 160));

            if (inventory == nullptr && itemCount > 1)
            {
                const std::size_t visibleItemCount =
                    std::min<std::size_t>(itemCount, 4);
                for (std::size_t itemIndex = 1;
                     itemIndex < visibleItemCount;
                     ++itemIndex)
                {
                    drawPixelText(
                        persistentItemNames[itemIndex],
                        {
                            cardLeft + cardWidth * 0.5f,
                            cardTop +
                                (112.f + 20.f * static_cast<float>(itemIndex)) *
                                    interfaceScale
                        },
                        1.f * interfaceScale,
                        sf::Color(220, 225, 233));
                }
                if (itemCount > visibleItemCount)
                {
                    drawPixelText(
                        "+" + std::to_string(itemCount - visibleItemCount) +
                            " MAS",
                        {
                            cardLeft + cardWidth * 0.5f,
                            cardTop + 190.f * interfaceScale
                        },
                        1.f * interfaceScale,
                        sf::Color(220, 225, 233));
                }
            }

            if (inventory != nullptr)
            {
                if (const auto* weapon =
                        dynamic_cast<const Weapon*>(topItem))
                {
                    drawPixelText(
                        "DANO " +
                            std::to_string(
                                static_cast<int>(weapon->getDamage())),
                        {cardLeft + cardWidth * 0.5f,
                         cardTop + 150.f * interfaceScale},
                        1.15f * interfaceScale,
                        sf::Color(220, 225, 233));
                    drawPixelText(
                        "BALAS " + std::to_string(weapon->getAmmo()),
                        {cardLeft + cardWidth * 0.5f,
                         cardTop + 178.f * interfaceScale},
                        1.15f * interfaceScale,
                        sf::Color(220, 225, 233));
                }
                else if (const auto* equipment =
                             dynamic_cast<const DefensiveEquipmentItem*>(
                                 topItem))
                {
                    drawPixelText(
                        "DURACION " +
                            std::to_string(static_cast<int>(
                                equipment->getDurabilityFraction() * 100.f)) +
                            "%",
                        {cardLeft + cardWidth * 0.5f,
                         cardTop + 154.f * interfaceScale},
                        1.15f * interfaceScale,
                        sf::Color(220, 225, 233));
                    drawPixelText(
                        equipment->getType() == ItemType::Mask
                            ? "PROTEGE DE VIRUS"
                            : "PROTECCION " +
                                  std::to_string(static_cast<int>(
                                      equipment->getDamageReduction() *
                                      100.f)) +
                                  "%",
                        {cardLeft + cardWidth * 0.5f,
                         cardTop + 180.f * interfaceScale},
                        1.05f * interfaceScale,
                        sf::Color(220, 225, 233));
                }
            }
        }

        const bool ammunitionOrder =
            game->getWeaponInventoryOrder() ==
            WeaponInventoryOrder::Ammunition;
        buyButton.setFillColor(sf::Color(57, 83, 62));
        buyButton.setOutlineColor(sf::Color(115, 205, 130));
        buyButton.setOutlineThickness(2.f);
        continueButton.setFillColor(sf::Color(45, 59, 78));
        continueButton.setOutlineColor(sf::Color(130, 170, 210));
        continueButton.setOutlineThickness(2.f);
        window->draw(buyButton);
        window->draw(continueButton);
        drawPixelText(
            ammunitionOrder ? "ORDENAR: MUNICION" : "ORDENAR: POTENCIA",
            buyButton.getPosition() + buyButton.getSize() / 2.f,
            1.7f * interfaceScale,
            sf::Color::White);
        drawPixelText(
            activeLevel != nullptr ? "CONTINUAR NIVEL" : "CERRAR TIENDA",
            continueButton.getPosition() + continueButton.getSize() / 2.f,
            1.7f * interfaceScale,
            sf::Color::White);
        if (!statusMessage.empty())
        {
            drawPixelText(
                statusMessage,
                {
                    detailsBounds.position.x + detailsBounds.size.x * 0.5f,
                    detailsBounds.position.y + detailsBounds.size.y -
                        20.f * interfaceScale
                },
                1.4f * interfaceScale,
                statusIsError
                    ? sf::Color(240, 130, 120)
                    : sf::Color(130, 220, 150));
        }
        return;
    }

    const ShopUpgradeCategory& upgrades =
        game->getShopUpgradeCatalog().at(categories[selectedCategory]);
    const std::vector<std::string>& upgradeIds = getVisibleUpgradeIds();
    for (std::size_t index = 0; index < itemRows.size(); ++index)
    {
        const std::string& id = upgradeIds[index];
        const ShopUpgradeDefinition& upgrade = upgrades.at(id);
        const int level = viewingWeaponUpgrades
            ? game->getWeaponUpgradeLevel(selectedWeaponId, id)
            : game->getShopUpgradeLevel(categories[selectedCategory], id);
        const std::uint64_t itemPrice =
            game->getShopUpgradePrice(
                categories[selectedCategory],
                id,
                viewingWeaponUpgrades ? selectedWeaponId : "");
        const bool selected = static_cast<int>(index) == selectedItem;
        itemRows[index].setFillColor(
            selected ? sf::Color(57, 60, 68) : sf::Color(32, 36, 46));
        itemRows[index].setOutlineColor(
            selected ? sf::Color(235, 190, 75) : sf::Color(95, 104, 118));
        itemRows[index].setOutlineThickness(selected ? 2.f : 1.f);
        window->draw(itemRows[index]);
        const sf::Vector2f rowSize = itemRows[index].getSize();
        const std::string& rowImagePath = viewingWeaponUpgrades
                ? upgrades.at(selectedWeaponId).imagePath
                : upgrade.imagePath;
        const auto texture = iconTextures.find(rowImagePath);
        float labelLeft = itemRows[index].getPosition().x + 14.f;
        if (texture != iconTextures.end())
        {
            const sf::Vector2u textureSize = texture->second->getSize();
            const float iconSize = std::min(
                40.f * interfaceScale,
                rowSize.y - 6.f);
            const float scale = std::min(
                iconSize / static_cast<float>(textureSize.x),
                iconSize / static_cast<float>(textureSize.y));
            sf::Sprite icon(*texture->second);
            icon.setScale({scale, scale});
            icon.setPosition({
                itemRows[index].getPosition().x + 8.f,
                itemRows[index].getPosition().y +
                    (rowSize.y - static_cast<float>(textureSize.y) * scale) / 2.f
            });
            window->draw(icon);
            labelLeft = itemRows[index].getPosition().x + 58.f;
        }
        else
        {
            const auto itemIcon = itemIcons.find(id);
            if (itemIcon != itemIcons.end())
            {
                itemIcon->second->drawInventoryIcon(
                    *window,
                    sf::FloatRect(
                        {
                            itemRows[index].getPosition().x + 8.f,
                            itemRows[index].getPosition().y + 3.f
                        },
                        {40.f * interfaceScale, 40.f * interfaceScale}));
                labelLeft = itemRows[index].getPosition().x + 58.f;
            }
        }
        const bool weaponOwned =
            upgrade.unlocksWeapon && game->ownsWeapon(id);
        std::string rowStatus;
        if (upgrade.unlocksWeapon)
        {
            rowStatus = level > 0
                ? (weaponOwned ? "EN INVENTARIO" : "INTERCAMBIADA")
                : "BLOQUEADA";
        }
        else if (upgrade.unlocksMeleeWeapon)
        {
            rowStatus = level > 0 ? "COMPRADA" : "DISPONIBLE";
        }
        else if (upgrade.equipmentKind != ShopEquipmentKind::None)
        {
            rowStatus = level > 0 ? "COMPRADO" : "DISPONIBLE";
        }
        else if (id == ShopUpgradeIds::Medkit)
        {
            rowStatus = "BOTIQUIN";
        }
        else
        {
            rowStatus = level >= upgrade.maximumLevel
                ? "MAXIMO"
                : "NIVEL " + std::to_string(level);
        }
        if (itemPrice > 0)
        {
            rowStatus += " PRECIO " + std::to_string(itemPrice);
        }
        drawPixelText(
            upgrade.name,
            {
                labelLeft +
                    static_cast<float>(upgrade.name.size()) * 6.f *
                        1.45f * interfaceScale / 2.f,
                itemRows[index].getPosition().y + rowSize.y * 0.34f
            },
            1.45f * interfaceScale,
            selected ? sf::Color::White : sf::Color(205, 210, 218));
        drawPixelText(
            rowStatus,
            {
                labelLeft +
                    static_cast<float>(rowStatus.size()) * 6.f *
                        1.1f * interfaceScale / 2.f,
                itemRows[index].getPosition().y + rowSize.y * 0.75f
            },
            1.1f * interfaceScale,
            (weaponOwned ||
             ((upgrade.unlocksMeleeWeapon || upgrade.equipmentKind !=
                  ShopEquipmentKind::None) &&
              level > 0))
                ? sf::Color(115, 225, 145)
                : sf::Color(170, 180, 193));
    }

    sf::RectangleShape details({
        detailsBounds.size.x,
        detailsBounds.size.y
    });
    details.setPosition(detailsBounds.position);
    details.setFillColor(sf::Color(29, 34, 45));
    details.setOutlineColor(sf::Color(83, 94, 110));
    details.setOutlineThickness(2.f);
    window->draw(details);

    const std::string& selectedId = upgradeIds[selectedItem];
    const ShopUpgradeDefinition& selectedUpgrade = upgrades.at(selectedId);
    const ShopUpgradeDefinition* selectedWeapon = viewingWeaponUpgrades
        ? &upgrades.at(selectedWeaponId)
        : nullptr;
    const int currentLevel = viewingWeaponUpgrades
        ? game->getWeaponUpgradeLevel(selectedWeaponId, selectedId)
        : game->getShopUpgradeLevel(categories[selectedCategory], selectedId);
    const std::uint64_t price = game->getShopUpgradePrice(
        categories[selectedCategory],
        selectedId,
        viewingWeaponUpgrades ? selectedWeaponId : "");
    const float detailsCenterX =
        detailsBounds.position.x + detailsBounds.size.x * 0.5f;
    drawPixelText(
        selectedUpgrade.name,
        {
            detailsCenterX,
            detailsBounds.position.y + 44.f * interfaceScale
        },
        2.8f * interfaceScale,
        sf::Color(245, 220, 155));
    const std::string& selectedImagePath = viewingWeaponUpgrades &&
            selectedWeapon != nullptr
        ? selectedWeapon->imagePath
        : selectedUpgrade.imagePath;
    const auto selectedTexture = iconTextures.find(selectedImagePath);
    if (selectedTexture != iconTextures.end())
    {
        const sf::Vector2u textureSize = selectedTexture->second->getSize();
        const float scale = std::min(
            140.f * interfaceScale / static_cast<float>(textureSize.x),
            92.f * interfaceScale / static_cast<float>(textureSize.y));
        sf::Sprite sprite(*selectedTexture->second);
        sprite.setScale({scale, scale});
        sprite.setPosition({
            detailsCenterX - static_cast<float>(textureSize.x) * scale / 2.f,
            detailsBounds.position.y + 76.f * interfaceScale
        });
        window->draw(sprite);
    }
    else
    {
        const auto itemIcon = itemIcons.find(selectedId);
        if (itemIcon != itemIcons.end())
        {
            itemIcon->second->drawInventoryIcon(
                *window,
                sf::FloatRect(
                    {
                        detailsCenterX - 70.f * interfaceScale,
                        detailsBounds.position.y + 76.f * interfaceScale
                    },
                    {
                        140.f * interfaceScale,
                        92.f * interfaceScale
                    }));
        }
    }

    const float textStartY =
        detailsBounds.position.y + 190.f * interfaceScale;
    drawPixelText(
        selectedUpgrade.description,
        {detailsCenterX, textStartY},
        1.55f * interfaceScale,
        sf::Color(210, 216, 225));
    const std::string progressionText =
        selectedId == ShopUpgradeIds::Medkit
            ? "CURACION: " +
                std::to_string(GameConfig::Medkit::MinimumHealAmount) +
                "-" +
                std::to_string(GameConfig::Medkit::MaximumHealAmount) +
                " HP"
            : "NIVEL ACTUAL: " + std::to_string(currentLevel) + " / " +
                std::to_string(selectedUpgrade.maximumLevel);
    drawPixelText(
        progressionText,
        {detailsCenterX, textStartY + 45.f * interfaceScale},
        1.8f * interfaceScale,
        sf::Color(220, 225, 233));

    if (selectedUpgrade.unlocksWeapon)
    {
        const int damageLevel =
            game->getWeaponUpgradeLevel(selectedId, ShopUpgradeIds::WeaponDamage);
        const int currentDamage =
            static_cast<int>(selectedUpgrade.weaponDamage) + damageLevel * 5;
        const int nextDamage = damageLevel >=
                upgrades.at(ShopUpgradeIds::WeaponDamage).maximumLevel
            ? currentDamage
            : currentDamage + 5;
        const bool unlocked = currentLevel > 0;
        drawPixelText(
            "ESTADO: " + std::string(unlocked ? "DESBLOQUEADA" : "BLOQUEADA"),
            {detailsCenterX, textStartY + 82.f * interfaceScale},
            1.8f * interfaceScale,
            unlocked ? sf::Color(115, 225, 145) : sf::Color(235, 125, 115));
        drawPixelText(
            "DANO ACTUAL: " + std::to_string(currentDamage) +
                " - DESPUES: " + std::to_string(nextDamage),
            {detailsCenterX, textStartY + 120.f * interfaceScale},
            1.8f * interfaceScale,
            sf::Color(255, 201, 111));
    }
    if (selectedUpgrade.unlocksMeleeWeapon)
    {
        std::string affinityName = "FUTURO";
        if (selectedUpgrade.meleeEraAffinity == MeleeEraAffinity::Past)
        {
            affinityName = "PREHISTORIA";
        }
        else if (
            selectedUpgrade.meleeEraAffinity == MeleeEraAffinity::Present)
        {
            affinityName = "PRESENTE";
        }
        const int enhancedDamage = static_cast<int>(
            std::lround(
                static_cast<float>(selectedUpgrade.meleeDamage) *
                (1.f +
                 static_cast<float>(selectedUpgrade.meleeEraBonusPercent) /
                     100.f)));
        drawPixelText(
            "DANO BASE: " +
                std::to_string(selectedUpgrade.meleeDamage) +
                "  ALCANCE: " +
                std::to_string(
                    static_cast<int>(selectedUpgrade.meleeRange)),
            {detailsCenterX, textStartY + 82.f * interfaceScale},
            1.6f * interfaceScale,
            sf::Color(255, 201, 111));
        drawPixelText(
            "ERA AFIN: " + affinityName + "  DANO: " +
                std::to_string(enhancedDamage) + " (+" +
                std::to_string(selectedUpgrade.meleeEraBonusPercent) + "%)",
            {detailsCenterX, textStartY + 120.f * interfaceScale},
            1.4f * interfaceScale,
            sf::Color(150, 220, 160));
    }
    if (selectedUpgrade.equipmentKind != ShopEquipmentKind::None)
    {
        const std::string durability =
            "DURACION: " +
            std::to_string(static_cast<int>(
                selectedUpgrade.equipmentDurability));
        const std::string protection =
            selectedUpgrade.equipmentKind == ShopEquipmentKind::Mask
                ? "PROTEGE CONTRA VIRUS EN PRESENTE 1"
                : "REDUCCION DE DANO: " +
                      std::to_string(static_cast<int>(
                          selectedUpgrade.equipmentDamageReduction * 100.f)) +
                      "%";
        drawPixelText(
            durability,
            {detailsCenterX, textStartY + 82.f * interfaceScale},
            1.6f * interfaceScale,
            sf::Color(255, 201, 111));
        drawPixelText(
            protection,
            {detailsCenterX, textStartY + 120.f * interfaceScale},
            1.35f * interfaceScale,
            sf::Color(150, 220, 160));
        std::string affinity = "UTIL EN TODAS LAS ERAS";
        if (selectedUpgrade.equipmentEraAffinity == EquipmentEra::Past)
        {
            affinity = selectedUpgrade.equipmentPreferredLevel == 3
                ? "AFINIDAD: PASADO 3 / MEDIEVAL"
                : "AFINIDAD: PASADO " +
                      std::to_string(
                          selectedUpgrade.equipmentPreferredLevel);
        }
        else if (selectedUpgrade.equipmentEraAffinity == EquipmentEra::Present)
        {
            affinity = "AFINIDAD: PRESENTE 1";
        }
        drawPixelText(
            affinity,
            {detailsCenterX, textStartY + 148.f * interfaceScale},
            1.2f * interfaceScale,
            sf::Color(210, 216, 225));
    }
    if (viewingWeaponUpgrades && selectedWeapon != nullptr)
    {
        const int weaponDamageLevel = game->getWeaponUpgradeLevel(
            selectedWeaponId,
            ShopUpgradeIds::WeaponDamage);
        const int fireRateLevel = game->getWeaponUpgradeLevel(
            selectedWeaponId,
            ShopUpgradeIds::FireRate);
        const int magazineLevel = game->getWeaponUpgradeLevel(
            selectedWeaponId,
            ShopUpgradeIds::MagazineCapacity);
        const int rangeLevel = game->getWeaponUpgradeLevel(
            selectedWeaponId,
            ShopUpgradeIds::WeaponRange);
        const float fireInterval =
            selectedWeapon->fireInterval *
            static_cast<float>(std::pow(0.9f, fireRateLevel));
        const float projectileDuration =
            GameConfig::Bullet::Lifetime *
            selectedWeapon->rangeMultiplier *
            (1.f + 0.15f * rangeLevel);
        const std::string statSummary =
            "DANO " +
            std::to_string(static_cast<int>(selectedWeapon->weaponDamage) +
                           weaponDamageLevel * 5) +
            " CARGADOR " +
            std::to_string(selectedWeapon->magazineCapacity + magazineLevel * 5);
        drawPixelText(
            statSummary,
            {detailsCenterX, textStartY + 82.f * interfaceScale},
            1.65f * interfaceScale,
            sf::Color(255, 201, 111));
        drawPixelText(
            "DISPARO " + formatSeconds(fireInterval) + " S  DURACION " +
                formatSeconds(projectileDuration) + " S",
            {detailsCenterX, textStartY + 115.f * interfaceScale},
            1.4f * interfaceScale,
            sf::Color(220, 225, 233));

        std::string effectPreview;
        if (selectedId == ShopUpgradeIds::WeaponDamage)
        {
            const int currentDamage =
                static_cast<int>(selectedWeapon->weaponDamage) +
                weaponDamageLevel * 5;
            const int nextDamage = currentLevel < selectedUpgrade.maximumLevel
                ? currentDamage + 5
                : currentDamage;
            effectPreview = "DANO: " + std::to_string(currentDamage) +
                            " > " + std::to_string(nextDamage);
        }
        else if (selectedId == ShopUpgradeIds::FireRate)
        {
            const float nextFireInterval =
                currentLevel < selectedUpgrade.maximumLevel
                    ? fireInterval * 0.9f
                    : fireInterval;
            effectPreview = "DISPARO: " + formatSeconds(fireInterval) +
                            " S > " + formatSeconds(nextFireInterval) + " S";
        }
        else if (selectedId == ShopUpgradeIds::MagazineCapacity)
        {
            const int currentCapacity =
                selectedWeapon->magazineCapacity + magazineLevel * 5;
            const int nextCapacity = currentLevel < selectedUpgrade.maximumLevel
                ? currentCapacity + 5
                : currentCapacity;
            effectPreview = "BALAS: " + std::to_string(currentCapacity) +
                            " > " + std::to_string(nextCapacity);
        }
        else if (selectedId == ShopUpgradeIds::WeaponRange)
        {
            const float nextDuration =
                currentLevel < selectedUpgrade.maximumLevel
                    ? projectileDuration * 1.15f
                    : projectileDuration;
            effectPreview = "DURACION: " + formatSeconds(projectileDuration) +
                            " S > " + formatSeconds(nextDuration) + " S";
        }
        drawPixelText(
            effectPreview,
            {detailsCenterX, textStartY + 148.f * interfaceScale},
            1.4f * interfaceScale,
            sf::Color(255, 201, 111));
    }

    const bool weaponList = selectedCategory == 0 && !viewingWeaponUpgrades;
    const bool weaponAlreadyUnlocked =
        weaponList &&
        game->getShopUpgradeLevel(ShopUpgradeIds::Weapons, selectedId) > 0;
    const bool weaponOwned =
        weaponList && game->ownsWeapon(selectedId);
    const bool maxed =
        selectedId != ShopUpgradeIds::Medkit &&
        currentLevel >= selectedUpgrade.maximumLevel;
    const bool affordable = game->getAccumulatedCoins() >= price;
    const bool canBuy = weaponList
        ? (weaponAlreadyUnlocked || affordable)
        : (!maxed && affordable);
    buyButton.setFillColor(
        canBuy ? sf::Color(57, 83, 62) : sf::Color(65, 53, 54));
    buyButton.setOutlineColor(
        canBuy ? sf::Color(115, 205, 130) : sf::Color(145, 102, 98));
    buyButton.setOutlineThickness(2.f);
    continueButton.setFillColor(sf::Color(45, 59, 78));
    continueButton.setOutlineColor(sf::Color(130, 170, 210));
    continueButton.setOutlineThickness(2.f);
    window->draw(buyButton);
    window->draw(continueButton);

    std::string buyLabel = weaponList && weaponAlreadyUnlocked
        ? (weaponOwned ? "MEJORAS DEL ARMA" : "RECUPERAR ARMA")
        : "COMPRAR - " + std::to_string(price);
    if (!weaponList && maxed)
    {
        buyLabel = selectedUpgrade.unlocksMeleeWeapon
            ? "YA COMPRADA"
            : (selectedUpgrade.equipmentKind != ShopEquipmentKind::None
                   ? "YA COMPRADO"
                   : "NIVEL MAXIMO");
    }
    else if (weaponList && !weaponAlreadyUnlocked && !affordable)
    {
        buyLabel = "FALTAN MONEDAS";
    }
    else if (!weaponList && !affordable)
    {
        buyLabel = "FALTAN MONEDAS";
    }
    drawPixelText(
        buyLabel,
        buyButton.getPosition() + buyButton.getSize() / 2.f,
        2.f * interfaceScale,
        canBuy ? sf::Color::White : sf::Color(190, 170, 170));

    if (selectedCategory == 0)
    {
        const bool canSwap = canSwapSelectedWeapon();
        swapButton.setFillColor(
            canSwap ? sf::Color(83, 64, 38) : sf::Color(55, 53, 52));
        swapButton.setOutlineColor(
            canSwap ? sf::Color(225, 180, 75) : sf::Color(105, 100, 95));
        swapButton.setOutlineThickness(2.f);
        window->draw(swapButton);

        const std::string targetWeaponId = viewingWeaponUpgrades
            ? selectedWeaponId
            : selectedId;
        const bool targetUnlocked =
            game->getShopUpgradeLevel(
                ShopUpgradeIds::Weapons,
                targetWeaponId) > 0;
        const bool targetOwned = game->ownsWeapon(targetWeaponId);
        const std::string swapLabel = !targetUnlocked
            ? "COMPRAR Y CAMBIAR"
            : (targetOwned ? "INTERCAMBIAR" : "RECUPERAR Y CAMBIAR");
        drawPixelText(
            swapLabel,
            swapButton.getPosition() + swapButton.getSize() / 2.f,
            1.6f * interfaceScale,
            canSwap ? sf::Color::White : sf::Color(170, 165, 160));
    }
    drawPixelText(
        activeLevel != nullptr ? "CONTINUAR NIVEL" : "CERRAR TIENDA",
        continueButton.getPosition() + continueButton.getSize() / 2.f,
        2.f * interfaceScale,
        sf::Color::White);

    if (viewingWeaponUpgrades)
    {
        weaponBackButton.setFillColor(sf::Color(45, 59, 78));
        weaponBackButton.setOutlineColor(sf::Color(130, 170, 210));
        weaponBackButton.setOutlineThickness(1.f);
        window->draw(weaponBackButton);
        drawPixelText(
            "VOLVER A ARMAS",
            weaponBackButton.getPosition() +
                weaponBackButton.getSize() / 2.f,
            1.2f * interfaceScale,
            sf::Color::White);
    }

    if (!statusMessage.empty())
    {
        drawPixelText(
            statusMessage,
            {
                detailsCenterX,
                detailsBounds.position.y + detailsBounds.size.y -
                    22.f * interfaceScale
            },
            1.5f * interfaceScale,
            statusIsError ? sf::Color(240, 130, 120) : sf::Color(130, 220, 150));
    }
}

void UpgradeShopState::drawPixelText(
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    const float advance = 6.f * pixelSize;
    const float width = static_cast<float>(text.size()) * advance - pixelSize;
    const float startX = center.x - width * 0.5f;
    const float startY = center.y - 3.5f * pixelSize;
    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        const char character =
            static_cast<char>(std::toupper(static_cast<unsigned char>(text[index])));
        const auto glyph = getPixelGlyphs().find(character);
        if (glyph == getPixelGlyphs().end())
        {
            continue;
        }

        for (int row = 0; row < 7; ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                if ((glyph->second[row] & (1 << (4 - column))) == 0)
                {
                    continue;
                }
                pixel.setPosition({
                    startX + static_cast<float>(index) * advance +
                        static_cast<float>(column) * pixelSize,
                    startY + static_cast<float>(row) * pixelSize
                });
                window->draw(pixel);
            }
        }
    }
}

int UpgradeShopState::getHoveredCategory(const sf::Vector2f& position) const
{
    for (std::size_t index = 0; index < categoryButtons.size(); ++index)
    {
        if (isHovered(categoryButtons[index], position))
        {
            return static_cast<int>(index);
        }
    }
    return -1;
}

int UpgradeShopState::getHoveredItem(const sf::Vector2f& position) const
{
    for (std::size_t index = 0; index < itemRows.size(); ++index)
    {
        if (isHovered(itemRows[index], position))
        {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool UpgradeShopState::isHovered(
    const sf::RectangleShape& button,
    const sf::Vector2f& position) const
{
    return button.getGlobalBounds().contains(position);
}

void UpgradeShopState::selectCategory(int index)
{
    if (index == static_cast<int>(categories.size()))
    {
        if (!viewingInventory)
        {
            viewingInventory = true;
            statusMessage.clear();
            updateLayout();
        }
        return;
    }
    if (index < 0 || index >= static_cast<int>(categories.size()))
    {
        return;
    }
    const bool wasViewingInventory = viewingInventory;
    viewingInventory = false;
    if (selectedCategory == index)
    {
        if (index == 0 && viewingWeaponUpgrades)
        {
            returnToWeaponList();
        }
        else if (wasViewingInventory)
        {
            updateLayout();
        }
        return;
    }

    viewingWeaponUpgrades = false;
    selectedWeaponId.clear();
    selectedCategory = index;
    selectedItem = 0;
    statusMessage.clear();
    updateLayout();
}

const std::vector<std::string>& UpgradeShopState::getVisibleUpgradeIds() const
{
    static const std::vector<std::string> empty;
    if (viewingInventory)
    {
        return empty;
    }

    return selectedCategory == 0 && viewingWeaponUpgrades
        ? weaponUpgradeIds
        : categoryUpgradeIds[selectedCategory];
}

void UpgradeShopState::openSelectedWeaponUpgrades()
{
    if (selectedCategory != 0 ||
        selectedItem >= static_cast<int>(categoryUpgradeIds[0].size()))
    {
        return;
    }

    selectedWeaponId = categoryUpgradeIds[0][selectedItem];
    if (!game->ownsWeapon(selectedWeaponId))
    {
        statusMessage = "ARMA NO DISPONIBLE EN EL INVENTARIO";
        statusIsError = true;
        return;
    }

    viewingWeaponUpgrades = true;
    selectedItem = 0;
    statusMessage.clear();
    updateLayout();
}

void UpgradeShopState::returnToWeaponList()
{
    if (!viewingWeaponUpgrades)
    {
        return;
    }

    viewingWeaponUpgrades = false;
    selectedWeaponId.clear();
    selectedItem = 0;
    statusMessage.clear();
    updateLayout();
}

void UpgradeShopState::purchaseSelectedUpgrade()
{
    if (game == nullptr)
    {
        return;
    }
    if (viewingInventory)
    {
        toggleWeaponOrder();
        return;
    }
    const std::string& category = categories[selectedCategory];
    const std::string& upgradeId = getVisibleUpgradeIds()[selectedItem];
    const ShopUpgradeDefinition& selectedUpgrade =
        game->getShopUpgradeCatalog().at(category).at(upgradeId);

    if (upgradeId == ShopUpgradeIds::Medkit)
    {
        if (!game->purchaseShopUpgrade(category, upgradeId))
        {
            statusMessage = game->getAccumulatedCoins() <
                    GameConfig::Medkit::ShopPrice
                ? "MONEDAS INSUFICIENTES"
                : "NO SE PUDO COMPRAR EL BOTIQUIN";
            statusIsError = true;
            return;
        }

        statusMessage = "BOTIQUIN COMPRADO PARA EL SIGUIENTE NIVEL";
        statusIsError = false;
        return;
    }

    const bool meleeWeaponPurchase = selectedUpgrade.unlocksMeleeWeapon;
    const bool equipmentPurchase =
        selectedUpgrade.equipmentKind != ShopEquipmentKind::None;

    if (selectedCategory == 0 && !viewingWeaponUpgrades)
    {
        const int weaponLevel = game->getShopUpgradeLevel(category, upgradeId);
        if (weaponLevel > 0)
        {
            if (!game->ownsWeapon(upgradeId))
            {
                if (!game->addOwnedWeapon(upgradeId))
                {
                    statusMessage = "NO SE PUDO RECUPERAR EL ARMA";
                    statusIsError = true;
                    return;
                }
                if (activeLevel != nullptr)
                {
                    activeLevel->applyShopUpgrades();
                }
                statusMessage = "ARMA RECUPERADA";
                statusIsError = false;
                return;
            }
            openSelectedWeaponUpgrades();
            return;
        }
        if (!game->purchaseShopUpgrade(category, upgradeId))
        {
            statusMessage = "MONEDAS INSUFICIENTES";
            statusIsError = true;
            return;
        }
        if (activeLevel != nullptr)
        {
            activeLevel->applyShopUpgrades();
        }
        openSelectedWeaponUpgrades();
        statusMessage = "ARMA DESBLOQUEADA";
        statusIsError = false;
        return;
    }

    const std::string weaponId =
        viewingWeaponUpgrades ? selectedWeaponId : "";
    if (!game->purchaseShopUpgrade(category, upgradeId, weaponId))
    {
        statusMessage =
            game->getShopUpgradePrice(category, upgradeId, weaponId) == 0
            ? "NIVEL MAXIMO"
            : "MONEDAS INSUFICIENTES";
        statusIsError = true;
        return;
    }

    if (activeLevel != nullptr)
    {
        activeLevel->applyShopUpgrades();
    }
    statusMessage = meleeWeaponPurchase
        ? "ARMA MELEE COMPRADA Y ANADIDA AL INVENTARIO"
        : (equipmentPurchase
               ? "EQUIPO COMPRADO Y ANADIDO AL INVENTARIO"
               : "MEJORA COMPRADA");
    statusIsError = false;
}

void UpgradeShopState::swapSelectedWeapon()
{
    if (!canSwapSelectedWeapon() || game == nullptr)
    {
        return;
    }

    const bool weaponAlreadyUnlocked = viewingWeaponUpgrades
        ? game->getShopUpgradeLevel(
              ShopUpgradeIds::Weapons,
              selectedWeaponId) > 0
        : game->getShopUpgradeLevel(
              ShopUpgradeIds::Weapons,
              categoryUpgradeIds[0][selectedItem]) > 0;
    const std::string weaponId = viewingWeaponUpgrades
        ? selectedWeaponId
        : categoryUpgradeIds[0][selectedItem];
    const bool weaponOwned = game->ownsWeapon(weaponId);
    const std::string weaponToReplace = activeLevel != nullptr
        ? activeLevel->getTopWeaponIdExcept(
              weaponOwned ? weaponId : "")
        : game->getTopOwnedWeaponIdExcept(
              weaponOwned ? weaponId : "");

    if (weaponToReplace.empty() || weaponToReplace == weaponId)
    {
        statusMessage = "NO HAY OTRA ARMA PARA CAMBIAR";
        statusIsError = true;
        return;
    }

    if (!weaponAlreadyUnlocked &&
        !game->purchaseShopUpgrade(ShopUpgradeIds::Weapons, weaponId))
    {
        statusMessage = "MONEDAS INSUFICIENTES";
        statusIsError = true;
        return;
    }

    if (weaponAlreadyUnlocked && !weaponOwned &&
        !game->addOwnedWeapon(weaponId))
    {
        statusMessage = "NO SE PUDO RECUPERAR EL ARMA";
        statusIsError = true;
        return;
    }

    game->discardOwnedWeapon(weaponToReplace);
    if (activeLevel != nullptr)
    {
        activeLevel->discardWeaponFromPlayer(weaponToReplace);
        activeLevel->applyShopUpgrades();
    }

    statusMessage = "ARMA INTERCAMBIADA";
    statusIsError = false;
}

void UpgradeShopState::toggleWeaponOrder()
{
    if (game == nullptr)
    {
        return;
    }

    const WeaponInventoryOrder nextOrder =
        game->getWeaponInventoryOrder() == WeaponInventoryOrder::Damage
        ? WeaponInventoryOrder::Ammunition
        : WeaponInventoryOrder::Damage;
    game->setWeaponInventoryOrder(nextOrder);
    if (activeLevel != nullptr)
    {
        activeLevel->applyShopUpgrades();
    }
    statusMessage = nextOrder == WeaponInventoryOrder::Ammunition
        ? "ARMAS ORDENADAS POR MUNICION"
        : "ARMAS ORDENADAS POR POTENCIA";
    statusIsError = false;
}

bool UpgradeShopState::canSwapSelectedWeapon() const
{
    if (game == nullptr || selectedCategory != 0 || viewingInventory)
    {
        return false;
    }

    const bool weaponAlreadyUnlocked = viewingWeaponUpgrades
        ? game->getShopUpgradeLevel(
              ShopUpgradeIds::Weapons,
              selectedWeaponId) > 0
        : (selectedItem >= 0 &&
           selectedItem < static_cast<int>(categoryUpgradeIds[0].size()) &&
           game->getShopUpgradeLevel(
               ShopUpgradeIds::Weapons,
               categoryUpgradeIds[0][selectedItem]) > 0);
    const std::string weaponId = viewingWeaponUpgrades
        ? selectedWeaponId
        : (selectedItem >= 0 &&
           selectedItem < static_cast<int>(categoryUpgradeIds[0].size())
               ? categoryUpgradeIds[0][selectedItem]
               : "");
    if (weaponId.empty())
    {
        return false;
    }

    const std::string currentWeaponId = activeLevel != nullptr
        ? activeLevel->getTopWeaponIdExcept(
              weaponAlreadyUnlocked ? weaponId : "")
        : game->getTopOwnedWeaponIdExcept(
              weaponAlreadyUnlocked ? weaponId : "");
    if (currentWeaponId.empty() || currentWeaponId == weaponId)
    {
        return false;
    }

    if (!weaponAlreadyUnlocked)
    {
        return game->getAccumulatedCoins() >=
            game->getShopUpgradePrice(ShopUpgradeIds::Weapons, weaponId);
    }
    return true;
}

void UpgradeShopState::continueToNextLevel()
{
    if (game == nullptr)
    {
        return;
    }

    if (activeLevel != nullptr)
    {
        game->startNextLevel();
    }
    else
    {
        game->requestPopState();
    }
}
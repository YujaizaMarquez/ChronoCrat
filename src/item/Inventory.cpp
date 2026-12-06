#include "item/Inventory.hpp"
#include "item/DefensiveEquipmentItem.hpp"
#include "item/Weapon.hpp"
#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <utility>

int ItemPriorityComparator::priority(const Item* item) const
{
    if (item == nullptr)
    {
        return 0;
    }

    switch (item->getType())
    {
    case ItemType::Weapon:
        if (const auto* weapon = dynamic_cast<const Weapon*>(item))
        {
            return weaponOrder == WeaponInventoryOrder::Ammunition
                ? weapon->getAmmo()
                : static_cast<int>(std::lround(weapon->getDamage() * 100.f));
        }
        break;
    case ItemType::HealthPotion:
        return static_cast<int>(std::lround(item->getDurability() * 100.f));
    case ItemType::GrayPotion:
        return 2;
    case ItemType::OrangePotion:
        return 1;
    case ItemType::MeleeWeapon:
        return static_cast<int>(std::lround(item->getDamage() * 100.f));
    case ItemType::Mask:
    case ItemType::Shield:
    case ItemType::Armor:
        if (const auto* equipment =
                dynamic_cast<const DefensiveEquipmentItem*>(item))
        {
            return equipment->getPriorityScore();
        }
        return static_cast<int>(std::lround(item->getDurability() * 100.f));
    case ItemType::ExplosiveBomb:
        return std::numeric_limits<int>::max();
    case ItemType::StaminaPotion:
    case ItemType::None:
    case ItemType::Coin:
        return 0;
    }

    return 0;
}

bool ItemPriorityComparator::operator()(
    const Item* left,
    const Item* right) const
{
    return std::greater<int>{}(priority(left), priority(right));
}

bool Inventory::addItem(std::unique_ptr<Item>&& item)
{
    if (!item)
    {
        return false;
    }

    const std::size_t slot = getSlotForType(item->getType());
    if (slot >= Capacity)
    {
        return false;
    }

    items.reserve(items.size() + 1);
    slots[slot].get_cmp().weaponOrder = weaponOrder;
    slots[slot].insert(item.get());
    items.push_back(std::move(item));
    return true;
}

std::unique_ptr<Item> Inventory::removeAt(std::size_t index)
{
    if (index >= Capacity || slots[index].is_empty())
    {
        return nullptr;
    }

    Item* selected = slots[index].get();
    const auto item = std::find_if(
        items.begin(),
        items.end(),
        [selected](const std::unique_ptr<Item>& candidate)
        {
            return candidate.get() == selected;
        });
    if (item == items.end())
    {
        return nullptr;
    }

    std::unique_ptr<Item> removed = std::move(*item);
    items.erase(item);
    rebuildSlot(index);
    return removed;
}

std::unique_ptr<Item> Inventory::removeItem(Item* item)
{
    if (item == nullptr)
    {
        return nullptr;
    }

    const auto ownedItem = std::find_if(
        items.begin(),
        items.end(),
        [item](const std::unique_ptr<Item>& candidate)
        {
            return candidate.get() == item;
        });
    if (ownedItem == items.end())
    {
        return nullptr;
    }

    std::unique_ptr<Item> removed = std::move(*ownedItem);
    items.erase(ownedItem);
    rebuildSlot(getSlotForType(removed->getType()));
    return removed;
}

std::unique_ptr<Item> Inventory::removeWeaponById(
    const std::string& weaponId)
{
    for (const std::unique_ptr<Item>& item : items)
    {
        const auto* weapon = dynamic_cast<const Weapon*>(item.get());
        if (weapon != nullptr && weapon->getWeaponId() == weaponId)
        {
            return removeItem(item.get());
        }
    }

    return nullptr;
}

Item* Inventory::get(std::size_t index)
{
    return index < Capacity && !slots[index].is_empty()
        ? slots[index].top()
        : nullptr;
}

const Item* Inventory::get(std::size_t index) const
{
    return index < Capacity && !slots[index].is_empty()
        ? slots[index].top()
        : nullptr;
}

Item* Inventory::findFirst(ItemType type)
{
    for (const std::unique_ptr<Item>& item : items)
    {
        if (item->getType() == type)
        {
            return item.get();
        }
    }

    return nullptr;
}

const Item* Inventory::findFirst(ItemType type) const
{
    for (const std::unique_ptr<Item>& item : items)
    {
        if (item->getType() == type)
        {
            return item.get();
        }
    }

    return nullptr;
}

std::size_t Inventory::count(ItemType type) const
{
    return static_cast<std::size_t>(std::count_if(
        items.begin(),
        items.end(),
        [type](const std::unique_ptr<Item>& item)
        {
            return item->getType() == type;
        }));
}

bool Inventory::contains(ItemType type) const
{
    return findFirst(type) != nullptr;
}

bool Inventory::containsWeaponId(const std::string& weaponId) const
{
    for (const std::unique_ptr<Item>& item : items)
    {
        const auto* weapon = dynamic_cast<const Weapon*>(item.get());
        if (weapon != nullptr && weapon->getWeaponId() == weaponId)
        {
            return true;
        }
    }

    return false;
}

std::string Inventory::getBestWeaponIdExcept(
    const std::string& excludedWeaponId) const
{
    const ItemPriorityComparator comparator{weaponOrder};
    const Weapon* bestWeapon = nullptr;
    int bestPriority = 0;

    for (const std::unique_ptr<Item>& item : items)
    {
        const auto* weapon = dynamic_cast<const Weapon*>(item.get());
        if (weapon == nullptr || weapon->getWeaponId() == excludedWeaponId)
        {
            continue;
        }

        const int priority = comparator.priority(weapon);
        if (bestWeapon == nullptr || priority > bestPriority)
        {
            bestWeapon = weapon;
            bestPriority = priority;
        }
    }

    return bestWeapon == nullptr ? std::string() : bestWeapon->getWeaponId();
}

std::size_t Inventory::countAt(std::size_t index) const
{
    return index < Capacity ? slots[index].size() : 0;
}

const std::vector<std::unique_ptr<Item>>& Inventory::getItems() const
{
    return items;
}

WeaponInventoryOrder Inventory::getWeaponOrder() const
{
    return weaponOrder;
}

void Inventory::setWeaponOrder(WeaponInventoryOrder order)
{
    if (weaponOrder == order)
    {
        return;
    }

    weaponOrder = order;
    slots[0].get_cmp().weaponOrder = order;
    rebuildSlot(0);
}

void Inventory::refreshPriorities()
{
    for (ItemHeap& slot : slots)
    {
        slot.clear();
        slot.get_cmp().weaponOrder = weaponOrder;
    }

    for (const std::unique_ptr<Item>& item : items)
    {
        const std::size_t slot = getSlotForType(item->getType());
        if (slot < Capacity)
        {
            slots[slot].insert(item.get());
        }
    }
}

std::size_t Inventory::size() const
{
    return items.size();
}

std::size_t Inventory::capacity() const
{
    return Capacity;
}

bool Inventory::hasSpace() const
{
    return true;
}

bool Inventory::empty() const
{
    return items.empty();
}

void Inventory::clear()
{
    for (ItemHeap& slot : slots)
    {
        slot.clear();
    }
    items.clear();
}

std::size_t Inventory::getSlotForType(ItemType type)
{
    switch (type)
    {
    case ItemType::Weapon:
    case ItemType::ExplosiveBomb:
        return 0;
    case ItemType::HealthPotion:
        return 1;
    case ItemType::StaminaPotion:
    case ItemType::GrayPotion:
    case ItemType::OrangePotion:
        return 2;
    case ItemType::MeleeWeapon:
        return 3;
    case ItemType::Mask:
    case ItemType::Shield:
    case ItemType::Armor:
        return 4;
    case ItemType::None:
    case ItemType::Coin:
        return Capacity;
    }

    return Capacity;
}

void Inventory::rebuildSlot(std::size_t index)
{
    if (index >= Capacity)
    {
        return;
    }

    slots[index].clear();
    slots[index].get_cmp().weaponOrder = weaponOrder;
    for (const std::unique_ptr<Item>& item : items)
    {
        if (getSlotForType(item->getType()) == index)
        {
            slots[index].insert(item.get());
        }
    }
}

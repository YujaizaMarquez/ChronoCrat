#pragma once

#include "GameConfig.hpp"
#include "item/Item.hpp"
#include <array>
#include <cstddef>
#include <heap.hpp>
#include <memory>
#include <string>
#include <vector>

class Weapon;
class DefensiveEquipmentItem;

enum class WeaponInventoryOrder
{
    Damage,
    Ammunition
};

struct InventoryItemSaveData
{
    ItemType type = ItemType::None;
    std::string id;
    int healAmount = 0;
    int ammo = 0;
    float durability = 0.f;
};

struct ItemPriorityComparator
{
    WeaponInventoryOrder weaponOrder = WeaponInventoryOrder::Damage;

    int priority(const Item* item) const;
    bool operator()(const Item* left, const Item* right) const;
};

class Inventory
{
public:
    static constexpr std::size_t Capacity = GameConfig::Inventory::Capacity;

    Inventory() = default;
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    bool addItem(std::unique_ptr<Item>&& item);
    std::unique_ptr<Item> removeAt(std::size_t index);
    std::unique_ptr<Item> removeItem(Item* item);
    std::unique_ptr<Item> removeWeaponById(const std::string& weaponId);

    Item* get(std::size_t index);
    const Item* get(std::size_t index) const;
    Item* findFirst(ItemType type);
    const Item* findFirst(ItemType type) const;
    bool contains(ItemType type) const;
    bool containsWeaponId(const std::string& weaponId) const;
    std::string getBestWeaponIdExcept(
        const std::string& excludedWeaponId = "") const;

    std::size_t countAt(std::size_t index) const;
    const std::vector<std::unique_ptr<Item>>& getItems() const;
    WeaponInventoryOrder getWeaponOrder() const;
    void setWeaponOrder(WeaponInventoryOrder order);
    void refreshPriorities();

    std::size_t size() const;
    std::size_t capacity() const;
    bool hasSpace() const;
    bool empty() const;
    void clear();

private:
    using ItemHeap = Designar::DynHeap<Item*, ItemPriorityComparator>;

    std::array<ItemHeap, Capacity> slots;
    std::vector<std::unique_ptr<Item>> items;
    WeaponInventoryOrder weaponOrder = WeaponInventoryOrder::Damage;

    static std::size_t getSlotForType(ItemType type);
    void rebuildSlot(std::size_t index);
};

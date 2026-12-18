#include "include/managers/Savemanager.hpp"
#include "include/GameConfig.hpp"
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace
{
std::string buildTimestamp()
{
    const std::time_t now = std::time(nullptr);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    char buffer[32];
    if (std::strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M", &localTime) > 0)
    {
        return std::string(buffer);
    }
    return "GUARDADO";
}
}

std::string SaveManager::getSlotFilepath(int slot)
{
    return "saves/slot" + std::to_string(slot) + ".json";
}

bool SaveManager::saveSlot(int slot, const SaveData& data)
{
    if (slot < 1 || slot > SlotCount)
    {
        return false;
    }
    return saveGame(data, getSlotFilepath(slot));
}

bool SaveManager::loadSlot(int slot, SaveData& outData)
{
    if (slot < 1 || slot > SlotCount)
    {
        return false;
    }
    return loadGame(outData, getSlotFilepath(slot));
}

bool SaveManager::hasSlot(int slot)
{
    if (slot < 1 || slot > SlotCount)
    {
        return false;
    }
    return hasSaveFile(getSlotFilepath(slot));
}

bool SaveManager::deleteSlot(int slot)
{
    if (slot < 1 || slot > SlotCount)
    {
        return false;
    }

    std::error_code error;
    const bool removed =
        std::filesystem::remove(getSlotFilepath(slot), error);
    if (error)
    {
        std::cerr << "[SaveManager] Error al eliminar ranura " << slot
                  << ": " << error.message() << "\n";
        return false;
    }
    return removed;
}

bool SaveManager::saveGame(const SaveData& data, const std::string& filepath)
{
    try
    {
        const std::filesystem::path path(filepath);
        if (path.has_parent_path())
        {
            std::filesystem::create_directories(path.parent_path());
        }

        nlohmann::json j;
        j["savedAt"] = data.savedAt.empty() ? buildTimestamp() : data.savedAt;
        j["currentEra"] = data.currentEra;
        j["levelId"] = data.levelId;
        j["accumulatedCoins"] = data.accumulatedCoins;
        j["weaponInventoryOrder"] = data.weaponInventoryOrder;

        nlohmann::json ownedWeaponsJson = nlohmann::json::array();
        for (std::size_t i = 0; i < data.ownedWeaponIds.size(); ++i)
        {
            ownedWeaponsJson.push_back(data.ownedWeaponIds[i]);
        }
        j["ownedWeaponIds"] = ownedWeaponsJson;

        nlohmann::json pendingMedkitsJson = nlohmann::json::array();
        for (std::size_t i = 0;
             i < data.pendingMedkitHealAmounts.size();
             ++i)
        {
            pendingMedkitsJson.push_back(
                data.pendingMedkitHealAmounts[i]);
        }
        j["pendingMedkitHealAmounts"] = pendingMedkitsJson;

        nlohmann::json completedJson = nlohmann::json::array();
        for (std::size_t i = 0; i < data.completedNodes.size(); ++i)
        {
            completedJson.push_back(data.completedNodes[i]);
        }
        j["completedNodes"] = completedJson;

        nlohmann::json gemFragmentsJson = nlohmann::json::array();
        for (bool collected : data.gemFragments)
        {
            gemFragmentsJson.push_back(collected);
        }
        j["gemFragments"] = gemFragmentsJson;

        nlohmann::json shopJson = nlohmann::json::object();
        for (const auto& categoryPair : data.shopUpgradeLevels)
        {
            nlohmann::json categoryObj = nlohmann::json::object();
            for (const auto& upgradePair : categoryPair.second)
            {
                categoryObj[upgradePair.first] = upgradePair.second;
            }
            shopJson[categoryPair.first] = categoryObj;
        }
        j["shopUpgradeLevels"] = shopJson;

        nlohmann::json weaponJson = nlohmann::json::object();
        for (const auto& weaponPair : data.weaponUpgradeLevels)
        {
            nlohmann::json weaponObj = nlohmann::json::object();
            for (const auto& upgradePair : weaponPair.second)
            {
                weaponObj[upgradePair.first] = upgradePair.second;
            }
            weaponJson[weaponPair.first] = weaponObj;
        }
        j["weaponUpgradeLevels"] = weaponJson;

        std::ofstream file(filepath);
        if (!file.is_open())
        {
            return false;
        }

        file << j.dump(4);
        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "[SaveManager] Error al guardar: " << e.what() << "\n";
        return false;
    }
}

bool SaveManager::loadGame(SaveData& outData, const std::string& filepath)
{
    try
    {
        std::ifstream file(filepath);
        if (!file.is_open())
        {
            return false;
        }

        nlohmann::json j;
        file >> j;

        outData = SaveData{};
        outData.savedAt = j.value("savedAt", std::string("GUARDADO"));
        outData.currentEra = j.value("currentEra", std::string("PASADO"));
        outData.levelId = j.value("levelId", 1);
        outData.accumulatedCoins = j.value("accumulatedCoins", std::uint64_t{0});
        outData.weaponInventoryOrder =
            j.value("weaponInventoryOrder", 0);
        outData.hasOwnedWeaponData =
            j.contains("ownedWeaponIds") &&
            j["ownedWeaponIds"].is_array();
        outData.ownedWeaponIds.clear();
        if (outData.hasOwnedWeaponData)
        {
            for (const auto& weaponId : j["ownedWeaponIds"])
            {
                if (weaponId.is_string())
                {
                    outData.ownedWeaponIds.append(
                        weaponId.get<std::string>());
                }
            }
        }

        outData.pendingMedkitHealAmounts.clear();
        if (j.contains("pendingMedkitHealAmounts") &&
            j["pendingMedkitHealAmounts"].is_array())
        {
            for (const auto& healAmount : j["pendingMedkitHealAmounts"])
            {
                if (!healAmount.is_number_integer())
                {
                    continue;
                }

                const int amount = healAmount.get<int>();
                if (amount >= GameConfig::Medkit::MinimumHealAmount &&
                    amount <= GameConfig::Medkit::MaximumHealAmount)
                {
                    outData.pendingMedkitHealAmounts.append(amount);
                }
            }
        }

        outData.completedNodes.clear();
        if (j.contains("completedNodes") && j["completedNodes"].is_array())
        {
            for (const auto& item : j["completedNodes"])
            {
                if (item.is_string())
                {
                    outData.completedNodes.append(item.get<std::string>());
                }
            }
        }

        outData.hasGemFragmentData = false;
        if (j.contains("gemFragments") &&
            j["gemFragments"].is_array() &&
            j["gemFragments"].size() == outData.gemFragments.size())
        {
            bool validGemFragmentData = true;
            for (std::size_t index = 0;
                 index < outData.gemFragments.size();
                 ++index)
            {
                const auto& fragment = j["gemFragments"][index];
                if (!fragment.is_boolean())
                {
                    validGemFragmentData = false;
                    break;
                }
                outData.gemFragments[index] = fragment.get<bool>();
            }
            outData.hasGemFragmentData = validGemFragmentData;
        }

        outData.shopUpgradeLevels.clear();
        if (j.contains("shopUpgradeLevels") && j["shopUpgradeLevels"].is_object())
        {
            for (auto catIt = j["shopUpgradeLevels"].begin();
                 catIt != j["shopUpgradeLevels"].end();
                 ++catIt)
            {
                if (!catIt.value().is_object())
                {
                    continue;
                }
                for (auto upgIt = catIt.value().begin();
                     upgIt != catIt.value().end();
                     ++upgIt)
                {
                    if (upgIt.value().is_number_integer())
                    {
                        outData.shopUpgradeLevels[catIt.key()][upgIt.key()] =
                            upgIt.value().get<int>();
                    }
                }
            }
        }

        outData.weaponUpgradeLevels.clear();
        if (j.contains("weaponUpgradeLevels") &&
            j["weaponUpgradeLevels"].is_object())
        {
            for (auto wepIt = j["weaponUpgradeLevels"].begin();
                 wepIt != j["weaponUpgradeLevels"].end();
                 ++wepIt)
            {
                if (!wepIt.value().is_object())
                {
                    continue;
                }
                for (auto upgIt = wepIt.value().begin();
                     upgIt != wepIt.value().end();
                     ++upgIt)
                {
                    if (upgIt.value().is_number_integer())
                    {
                        outData.weaponUpgradeLevels[wepIt.key()][upgIt.key()] =
                            upgIt.value().get<int>();
                    }
                }
            }
        }

        return true;
    }
    catch (const std::exception& e)
    {
        std::cerr << "[SaveManager] Error al cargar JSON: " << e.what() << "\n";
        return false;
    }
}

bool SaveManager::hasSaveFile(const std::string& filepath)
{
    return std::filesystem::exists(filepath);
}
#pragma once

#include "config/AppConfig.hpp"

class ConfigStore {
public:
    [[nodiscard]] AppConfig load() const;
    void save(const AppConfig& config) const;
};
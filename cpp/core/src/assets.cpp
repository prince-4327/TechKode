#include "fusionx/assets.h"

#include <stdexcept>

namespace fusionx {

void AssetRegistry::Register(const AssetRecord& asset) {
  assets_[asset.id] = asset;
}

bool AssetRegistry::Exists(const std::string& id) const {
  return assets_.contains(id);
}

AssetRecord AssetRegistry::Get(const std::string& id) const {
  auto it = assets_.find(id);
  if (it == assets_.end()) {
    throw std::runtime_error("asset not found: " + id);
  }
  return it->second;
}

}  // namespace fusionx

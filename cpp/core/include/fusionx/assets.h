#pragma once

#include <string>
#include <unordered_map>

namespace fusionx {

enum class AssetType {
  Texture,
  Mesh,
  Sound,
  Script,
  Unknown
};

struct AssetRecord {
  std::string id;
  AssetType type{AssetType::Unknown};
  std::string source_path;
  bool generated_by_ai{false};
};

class AssetRegistry {
 public:
  void Register(const AssetRecord& asset);
  bool Exists(const std::string& id) const;
  AssetRecord Get(const std::string& id) const;
  std::size_t Count() const { return assets_.size(); }

 private:
  std::unordered_map<std::string, AssetRecord> assets_;
};

}  // namespace fusionx

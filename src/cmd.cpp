#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <json.hpp>
#include <cpr/cpr.h>
#include <vector>
#include "cmd.h"
#include "exceptions.hpp"

std::string get_api_key(const std::string& key_path) {
  using namespace acheron::exceptions;
  
  std::ifstream file(key_path);
  std::stringstream buffer;

  if (!file.is_open()) {
    throw InvalidData("data: no api key was supplied");
  }

  buffer << file.rdbuf();

  return buffer.str();
}

nlohmann::json get_channel_data(const std::string& file_path) {
  using nlohmann::json;
  using namespace acheron::exceptions;
  
  std::ifstream file(file_path);

  std::cout << file_path;
  if (!file.is_open()) {
    throw FileError("data: could not find file");
  }

  try {
    return json::parse(file);
  } catch (...) {
    return json::object();
  }
}

void verify_data(nlohmann::json& data) {
  using namespace acheron::exceptions;
  
  if (data.empty()) {
    throw InvalidData("data: could not find vtuber data");
  }
}

std::string parse_channel_ids(const nlohmann::json& vtuber_channel_data) {
  std::stringstream buffer;

  for (const auto& [channel_id, _] : vtuber_channel_data.items()) {
    buffer << channel_id;
  }

  return buffer.str();
}

nlohmann::json get_videos_info(const std::string& api_key, const std::string& channel_ids) {
  using namespace acheron::exceptions;
  using nlohmann::json;

  cpr::Response response = cpr::Get(
    cpr::Url{"https://holodex.net/api/v2/users/live"},
    cpr::Authentication{"X-HEADER-API", api_key, cpr::AuthMode::BASIC},
    cpr::Parameters{{"channels", channel_ids}}
  );

  if (response.status_code != 200) {
    throw BadResponse(std::format("API: API returned with error code {}", response.status_code));
  }

  try {
    return json::parse(response.text);
  } catch (...) {
    throw BadResponse("API: Unable to parse response from json (potentially bad response);");
  }
}

bool is_valid(const nlohmann::json& video_json, const nlohmann::json& vtuber_channel_data) {
  if (
    !video_json.contains("id") ||
    !video_json.contains("status") ||
    !vtuber_channel_data.contains(video_json["id"])
  ) {
    return false;
  }

  return true;
}

void get_live_channels(const nlohmann::json& channel_info, nlohmann::json& vtuber_channel_data) {  
  for (const auto& video_json : channel_info) {

    if (!is_valid(channel_info, vtuber_channel_data)) {
      continue;
    }

    if (video_json["status"] != "live") {
      continue;
    }
    
    vtuber_channel_data[video_json["id"]]["is_live"] == true;
  }
}

void add_live_info(nlohmann::json& vtuber_channel_data, const std::string& api_key) {
  using nlohmann::json;

  std::string channel_ids = parse_channel_ids(vtuber_channel_data);
  json videos_info = get_videos_info(api_key, channel_ids);
  get_live_channels(videos_info, vtuber_channel_data);
}

std::string parse_vtuber_channel_data(const nlohmann::json& vtuber_channel_data) {
  using nlohmann::json;

  std::stringstream buffer;
  
  for (const auto& [name, details] : vtuber_channel_data.items()) {
    std::string status = (details["is_live"].get<bool>()) ? "Live!" : "Not Live";
    
    buffer << name << status << std::endl;
  }

  return buffer.str();
}

void acheron::cmd::holowil(const std::string& data_folder, std::string api_key) {
  using nlohmann::json;

  if (api_key == "") {
    api_key = get_api_key(data_folder + "/api_key.key");
  }

  json vtuber_channel_data = get_channel_data(data_folder + "/vtubers.json");

  verify_data(vtuber_channel_data);
  add_live_info(vtuber_channel_data, api_key);
  std::string live_vtubers = parse_vtuber_channel_data(vtuber_channel_data);

  std::cout << live_vtubers << std::endl;
}

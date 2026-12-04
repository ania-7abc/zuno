#pragma once

#include <librats/node/node.h>
#include <librats/util/json.h>

#include <chrono>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

namespace zuno {

class node_config {
public:
  std::string data_dir;
  uint16_t listen_port = 0;
  std::string name;
  std::string handler;
  std::function<void()> on_peers_changed;
};

struct person {
  // NOLINTBEGIN
  std::string id;
  std::string name;
  std::string handle;
  bool online = false;
  int64_t last_seen = 0; // Unix timestamp
  // NOLINTEND

  [[nodiscard]] auto to_json() const -> librats::Json {
    librats::Json obj;
    obj["id"] = id;         // NOLINT
    obj["name"] = name;     // NOLINT
    obj["handle"] = handle; // NOLINT
    obj["online"] = online; // NOLINT
    if (!online) {
      obj["lastSeen"] = last_seen; // NOLINT
    }
    return obj;
  }
};

enum class message_status : uint8_t {
  sent,
  read,
};

struct message {
  // NOLINTBEGIN
  std::string id;
  std::string sender_id;
  std::string text;
  int64_t created_at; // Unix timestamp
  message_status status;
  std::string reply_to_id = "";
  // NOLINTEND

  [[nodiscard]] auto to_json() const -> librats::Json {
    librats::Json obj;
    obj["id"] = id;                                                   // NOLINT
    obj["senderId"] = sender_id;                                      // NOLINT
    obj["text"] = text;                                               // NOLINT
    obj["createdAt"] = created_at;                                    // NOLINT
    obj["status"] = status == message_status::sent ? "sent" : "read"; // NOLINT
    if (!reply_to_id.empty()) {
      obj["replyToId"] = reply_to_id; // NOLINT
    }
    return obj;
  }
};

struct chat {
  // NOLINTBEGIN
  std::string id;
  std::string title;
  std::string contact_id;
  std::size_t unread;
  int64_t last_message_at; // Unix timestamp
  std::string typing_user_id = "";
  // NOLINTEND

  [[nodiscard]] auto to_json() const -> librats::Json {
    librats::Json obj;
    obj["id"] = id;                         // NOLINT
    obj["title"] = title;                   // NOLINT
    obj["contactId"] = contact_id;          // NOLINT
    obj["unread"] = unread;                 // NOLINT
    obj["lastMessageAt"] = last_message_at; // NOLINT
    if (!typing_user_id.empty()) {
      obj["typingUserId"] = typing_user_id; // NOLINT
    }
    return obj;
  }
};

class zuno {
public:
  explicit zuno(node_config config);
  ~zuno();

  zuno(const zuno &) = delete;
  auto operator=(const zuno &) -> zuno & = delete;
  zuno(zuno &&) = delete;
  auto operator=(zuno &&) -> zuno & = delete;

  auto get_peers() const -> std::vector<person>;
  auto get_chats() const -> std::vector<chat>;
  auto get_message(const std::string &chat_id) -> std::vector<message>;

  void send_message(const std::string &chat_id, std::string text);

  auto get_profile() const -> person;

private:
  static auto make_config(const node_config &c) -> librats::NodeConfig;
  static auto now_ms() -> int64_t;
  void notify_peers_changed() const;

  node_config m_config;
  librats::Node m_node;
  mutable std::mutex m_mutex;
  std::vector<person> m_peers;

  std::size_t m_msg_seq = 0;

  std::vector<chat> m_chats;
  std::unordered_map<std::string, std::vector<message>> m_messages;
};

} // namespace zuno

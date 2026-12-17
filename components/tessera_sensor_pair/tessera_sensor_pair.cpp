#include "tessera_sensor_pair.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace esphome::tessera_sensor_pair {

namespace ui = tessera::ui;
using tessera::Font;

namespace {

constexpr uint32_t ICON_BATTERY_HIGH = 0xF12A3;
constexpr uint32_t ICON_BRIGHTNESS = 0xF00DE;
constexpr uint32_t ICON_CURRENT = 0xF1480;
constexpr uint32_t ICON_FLASH = 0xF0241;
constexpr uint32_t ICON_GAUGE = 0xF029A;
constexpr uint32_t ICON_LIGHTNING = 0xF140B;
constexpr uint32_t ICON_MOLECULE_CO2 = 0xF07E4;
constexpr uint32_t ICON_SINE_WAVE = 0xF095B;
constexpr uint32_t ICON_TEMPERATURE = 0xF050F;
constexpr uint32_t ICON_THERMOMETER_LINES = 0xF0510;
constexpr uint32_t ICON_WATER = 0xF058C;
constexpr uint32_t ICON_WATER_PERCENT = 0xF058E;
constexpr uint32_t ICON_WEATHER_RAINY = 0xF0597;
constexpr uint32_t ICON_WEATHER_WINDY = 0xF059D;
constexpr uint32_t ICON_GAS_METER = 0xF1A59;

void copy_text(char *destination, size_t capacity, const char *source) {
  if (!capacity) return;
  if (!source) source = "";

  size_t length = std::strlen(source);
  if (length >= capacity) {
    length = capacity - 1;
    // Avoid leaving a partial UTF-8 character at the end of a bounded Home Assistant text.
    while (length && (static_cast<uint8_t>(source[length]) & 0xC0) == 0x80) --length;
  }
  std::memcpy(destination, source, length);
  destination[length] = '\0';
}

bool is_unavailable(const char *state) {
  return std::strcmp(state, "unknown") == 0 || std::strcmp(state, "unavailable") == 0;
}

int decimal_places_from_option(const char *value) {
  if (value && std::strcmp(value, "0") == 0) return 0;
  if (value && std::strcmp(value, "2") == 0) return 2;
  return 1;
}

std::string format_numeric_state(const char *state, int decimal_places) {
  if (!state || !*state) return state ? state : "";

  char *end = nullptr;
  const double value = std::strtod(state, &end);
  if (end == state || *end != '\0' || !std::isfinite(value)) return state;

  char formatted[384]{};
  const int length = std::snprintf(formatted, sizeof(formatted), "%.*f", decimal_places, value);
  if (length < 0 || static_cast<size_t>(length) >= sizeof(formatted)) return state;
  return formatted;
}

uint32_t icon_from_name(const char *name) {
  if (!name || !*name) return 0;
  if (std::strncmp(name, "mdi:", 4) == 0) name += 4;

  if (std::strcmp(name, "thermometer") == 0 || std::strcmp(name, "home-thermometer") == 0 ||
      std::strcmp(name, "home-thermometer-outline") == 0)
    return ICON_TEMPERATURE;
  if (std::strcmp(name, "thermometer-lines") == 0) return ICON_THERMOMETER_LINES;
  if (std::strcmp(name, "water-percent") == 0 || std::strcmp(name, "humidity") == 0) return ICON_WATER_PERCENT;
  if (std::strcmp(name, "molecule-co2") == 0 || std::strcmp(name, "molecule") == 0) return ICON_MOLECULE_CO2;
  if (std::strcmp(name, "gauge") == 0 || std::strcmp(name, "speedometer") == 0) return ICON_GAUGE;
  if (std::strcmp(name, "flash") == 0) return ICON_FLASH;
  if (std::strcmp(name, "lightning-bolt") == 0) return ICON_LIGHTNING;
  if (std::strcmp(name, "battery") == 0 || std::strcmp(name, "battery-high") == 0) return ICON_BATTERY_HIGH;
  if (std::strcmp(name, "water") == 0) return ICON_WATER;
  if (std::strcmp(name, "weather-rainy") == 0 || std::strcmp(name, "weather-pouring") == 0)
    return ICON_WEATHER_RAINY;
  if (std::strcmp(name, "weather-windy") == 0 || std::strcmp(name, "weather-windy-variant") == 0)
    return ICON_WEATHER_WINDY;
  if (std::strcmp(name, "current-ac") == 0 || std::strcmp(name, "current-dc") == 0) return ICON_CURRENT;
  if (std::strcmp(name, "sine-wave") == 0) return ICON_SINE_WAVE;
  if (std::strcmp(name, "meter-gas") == 0) return ICON_GAS_METER;
  if (std::strcmp(name, "brightness-5") == 0 || std::strcmp(name, "brightness-6") == 0)
    return ICON_BRIGHTNESS;
  return 0;
}

uint32_t icon_for_device_class(const char *device_class) {
  if (std::strcmp(device_class, "temperature") == 0) return ICON_TEMPERATURE;
  if (std::strcmp(device_class, "humidity") == 0) return ICON_WATER_PERCENT;
  if (std::strcmp(device_class, "carbon_dioxide") == 0 || std::strcmp(device_class, "carbon_monoxide") == 0)
    return ICON_MOLECULE_CO2;
  if (std::strcmp(device_class, "power") == 0) return ICON_FLASH;
  if (std::strcmp(device_class, "energy") == 0) return ICON_LIGHTNING;
  if (std::strcmp(device_class, "battery") == 0) return ICON_BATTERY_HIGH;
  if (std::strcmp(device_class, "water") == 0 || std::strcmp(device_class, "moisture") == 0)
    return ICON_WATER;
  if (std::strcmp(device_class, "wind_speed") == 0) return ICON_WEATHER_WINDY;
  if (std::strcmp(device_class, "precipitation") == 0) return ICON_WEATHER_RAINY;
  if (std::strcmp(device_class, "voltage") == 0 || std::strcmp(device_class, "current") == 0)
    return ICON_CURRENT;
  if (std::strcmp(device_class, "frequency") == 0) return ICON_SINE_WAVE;
  if (std::strcmp(device_class, "gas") == 0) return ICON_GAS_METER;
  if (std::strcmp(device_class, "illuminance") == 0) return ICON_BRIGHTNESS;
  if (std::strcmp(device_class, "pressure") == 0) return ICON_GAUGE;
  return ICON_GAUGE;
}

}  // namespace

class SensorPairTile : public tessera::Tile {
 public:
  explicit SensorPairTile(TesseraSensorPair *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &context) override {
    width_ = context.width;
    height_ = context.height;
    copy_text(primary_entity_, sizeof(primary_entity_), context.options["primary"] | "");
    copy_text(name_override_, sizeof(name_override_), context.options["name_override"] | "");
    primary_decimals_ = decimal_places_from_option(context.options["primary_decimals"] | "1");
    secondary_decimals_ = decimal_places_from_option(context.options["secondary_decimals"] | "1");

    primary_value_label_ = ui::label(context.parent, Font::DIGITS, theme::INK);
    primary_unit_label_ = ui::label(context.parent, Font::BODY, theme::MUTED);
    secondary_value_label_ = ui::label(context.parent, Font::BODY_LARGE, theme::MUTED);
    secondary_unit_label_ = ui::label(context.parent, Font::BODY, theme::MUTED);
    icon_label_ = ui::label(context.parent, Font::ICON_SMALL, theme::ACCENT);
    name_label_ = ui::label(context.parent, Font::BODY, theme::INK);

    lv_obj_set_style_text_align(primary_value_label_, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_style_text_align(primary_unit_label_, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_style_text_align(secondary_value_label_, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_style_text_align(secondary_unit_label_, LV_TEXT_ALIGN_LEFT, 0);
    lv_obj_set_style_text_align(icon_label_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_align(name_label_, LV_TEXT_ALIGN_LEFT, 0);

    lv_obj_set_width(name_label_, std::max(1, width_ - ui::line_height(Font::ICON_SMALL) - ui::px(2)));
    ui::marquee(name_label_);
    dirty_ = true;
  }

  void on_state(JsonObjectConst data) override {
    JsonObjectConst entities = data["entities"].as<JsonObjectConst>();
    JsonObjectConst primary = entities["primary"].as<JsonObjectConst>();
    JsonObjectConst primary_attributes = primary["attributes"].as<JsonObjectConst>();
    JsonObjectConst secondary = entities["secondary"].as<JsonObjectConst>();
    JsonObjectConst secondary_attributes = secondary["attributes"].as<JsonObjectConst>();

    primary_selected_ = primary["state"].is<const char *>() || primary["name"].is<const char *>();
    secondary_selected_ = secondary["state"].is<const char *>() || secondary["name"].is<const char *>();
    copy_text(primary_state_, sizeof(primary_state_), primary["state"] | "");
    copy_text(primary_name_, sizeof(primary_name_), primary["name"] | "");
    copy_text(primary_unit_, sizeof(primary_unit_), primary_attributes["unit_of_measurement"] | "");
    copy_text(secondary_state_, sizeof(secondary_state_), secondary["state"] | "");
    copy_text(secondary_unit_, sizeof(secondary_unit_), secondary_attributes["unit_of_measurement"] | "");

    const char *icon = primary_attributes["icon"] | "";
    const char *device_class = primary_attributes["device_class"] | "";
    icon_codepoint_ = icon_from_name(icon);
    if (!icon_codepoint_) icon_codepoint_ = icon_for_device_class(device_class);
    dirty_ = true;
  }

  void on_tick(uint32_t epoch) override {
    (void) epoch;
    if (!dirty_) return;
    paint();
    dirty_ = false;
  }

  void on_theme() override {
    ui::set_color(primary_value_label_, theme::INK);
    ui::set_color(primary_unit_label_, theme::MUTED);
    ui::set_color(secondary_value_label_, theme::MUTED);
    ui::set_color(secondary_unit_label_, theme::MUTED);
    ui::set_color(icon_label_, theme::ACCENT);
    ui::set_color(name_label_, theme::INK);
  }

  void on_tap() override {
#ifdef TESSERA_PLUGIN_API_HAS_OPEN_HISTORY
    tessera::open_history(primary_entity_, primary_name_, primary_state_, primary_unit_);
#endif
  }

 private:
  bool pair_fits(Font primary_font, const std::string &primary, const std::string &primary_unit,
                 Font secondary_font, const std::string &secondary, const std::string &secondary_unit) const {
    const int primary_value_width = std::max(1, ui::text_width(primary, primary_font));
    const int secondary_value_width = std::max(1, ui::text_width(secondary, secondary_font));
    const int primary_unit_width = primary_unit.empty() ? 0 : ui::text_width(primary_unit, Font::BODY);
    const int secondary_unit_width = secondary_unit.empty() ? 0 : ui::text_width(secondary_unit, Font::BODY);
    const int value_column_width = std::max(primary_value_width, secondary_value_width);
    const int unit_column_width = std::max(primary_unit_width, secondary_unit_width);
    const int gap = unit_column_width == 0 ? 0 : ui::mm(1);
    return value_column_width + gap + unit_column_width <= width_;
  }

  std::string primary_text() const {
    if (!primary_selected_) return plugin_->text("select_primary");
    if (std::strcmp(primary_state_, "unknown") == 0) return plugin_->text("unknown");
    if (std::strcmp(primary_state_, "unavailable") == 0) return plugin_->text("unavailable");
    return format_numeric_state(primary_state_, primary_decimals_);
  }

  std::string secondary_text() const {
    if (!secondary_selected_) return plugin_->text("select_secondary");
    if (std::strcmp(secondary_state_, "unknown") == 0) return plugin_->text("unknown");
    if (std::strcmp(secondary_state_, "unavailable") == 0) return plugin_->text("unavailable");
    return format_numeric_state(secondary_state_, secondary_decimals_);
  }

  void place_pair(lv_obj_t *value_label, lv_obj_t *unit_label, const std::string &value, const std::string &unit,
                  Font value_font, int value_x, int value_width, int unit_x, int unit_width, int y) const {
    const int value_height = ui::line_height(value_font);
    const int unit_height = ui::line_height(Font::BODY);
    ui::set_font(value_label, value_font);
    ui::set_text(value_label, value);
    lv_obj_set_width(value_label, value_width);
    lv_obj_set_height(value_label, value_height);
    lv_obj_set_pos(value_label, value_x, y);

    ui::set_text(unit_label, unit);
    lv_obj_set_width(unit_label, std::max(1, unit_width));
    lv_obj_set_height(unit_label, unit_height);
    lv_obj_set_pos(unit_label, unit_x, y + std::max(0, value_height - unit_height));
  }

  void paint() {
    const std::string primary = primary_text();
    const std::string secondary = secondary_text();
    const std::string primary_unit = primary_selected_ && !is_unavailable(primary_state_) ? primary_unit_ : "";
    const std::string secondary_unit = secondary_selected_ && !is_unavailable(secondary_state_) ? secondary_unit_ : "";

    const int icon_height = ui::line_height(Font::ICON_SMALL);
    const int name_height = ui::line_height(Font::BODY);
    const int header_height = std::max(icon_height, name_height);
    const int compact = height_ < ui::mm(32);
    const int padding = compact ? ui::px(1) : ui::mm(2);
    const int gap = compact ? ui::px(1) : ui::mm(2);
    Font main_font = Font::BODY;
    Font second_font = Font::BODY;
    bool found_font_pair = false;
    for (Font candidate_main : {Font::DIGITS, Font::VALUE, Font::HEADLINE, Font::TITLE, Font::BODY_LARGE, Font::BODY}) {
      if (candidate_main == Font::DIGITS && !ui::covers(primary, candidate_main)) continue;
      for (Font candidate_second : {Font::BODY_LARGE, Font::BODY}) {
        const int candidate_secondary_height = ui::line_height(candidate_second);
        const int candidate_primary_room =
            std::max(ui::line_height(Font::BODY),
                     height_ - 2 * padding - header_height - candidate_secondary_height - 2 * gap);
        if (ui::line_height(candidate_main) > candidate_primary_room) continue;
        if (!pair_fits(candidate_main, primary, primary_unit, candidate_second, secondary, secondary_unit)) continue;

        main_font = candidate_main;
        second_font = candidate_second;
        found_font_pair = true;
        break;
      }
      if (found_font_pair) break;
    }

    const int secondary_height = ui::line_height(second_font);
    const int primary_height = ui::line_height(main_font);
    const int header_y = padding;
    const int primary_y = header_y + header_height + gap;
    const int secondary_y = primary_y + primary_height + gap;

    const int primary_value_width = std::max(1, ui::text_width(primary, main_font));
    const int secondary_value_width = std::max(1, ui::text_width(secondary, second_font));
    int value_column_width = std::min(width_, std::max(primary_value_width, secondary_value_width));
    const int primary_unit_width = primary_unit.empty() ? 0 : ui::text_width(primary_unit, Font::BODY);
    const int secondary_unit_width = secondary_unit.empty() ? 0 : ui::text_width(secondary_unit, Font::BODY);
    int unit_column_width = std::min(width_, std::max(primary_unit_width, secondary_unit_width));
    int unit_gap = unit_column_width == 0 ? 0 : ui::mm(1);
    if (value_column_width + unit_gap + unit_column_width > width_) unit_gap = 0;
    if (value_column_width + unit_column_width > width_)
      unit_column_width = std::max(0, width_ - value_column_width);
    if (unit_column_width == 0) unit_gap = 0;

    const int total_width = std::min(width_, value_column_width + unit_gap + unit_column_width);
    const int pair_x = std::max(0, (width_ - total_width) / 2);
    const int unit_x = pair_x + value_column_width + unit_gap;
    place_pair(primary_value_label_, primary_unit_label_, primary, primary_unit, main_font, pair_x,
               value_column_width, unit_x, unit_column_width, primary_y);
    place_pair(secondary_value_label_, secondary_unit_label_, secondary, secondary_unit, second_font, pair_x,
               value_column_width, unit_x, unit_column_width, secondary_y);

    const int icon_width = std::min(width_, std::max(icon_height, ui::px(14)));
    const int header_gap = ui::px(2);
    ui::set_text(icon_label_, ui::icon(icon_codepoint_));
    lv_obj_set_width(icon_label_, icon_width);
    lv_obj_set_height(icon_label_, icon_height);
    lv_obj_set_pos(icon_label_, 0, header_y + (header_height - icon_height) / 2);

    const int name_width = std::max(1, width_ - icon_width - header_gap);
    const char *name = name_override_[0] ? name_override_ : primary_name_;
    if (!name[0]) name = plugin_->text("select_primary");
    ui::set_text(name_label_, name);
    lv_obj_set_width(name_label_, name_width);
    lv_obj_set_height(name_label_, name_height);
    lv_obj_set_pos(name_label_, icon_width + header_gap, header_y + (header_height - name_height) / 2);
  }

  TesseraSensorPair *plugin_;
  int width_ = 0;
  int height_ = 0;
  int primary_decimals_ = 1;
  int secondary_decimals_ = 1;
  bool primary_selected_ = false;
  bool secondary_selected_ = false;
  bool dirty_ = true;
  char name_override_[65]{};
  char primary_entity_[65]{};
  char primary_state_[49]{};
  char primary_name_[49]{};
  char primary_unit_[49]{};
  char secondary_state_[49]{};
  char secondary_unit_[49]{};
  uint32_t icon_codepoint_ = ICON_GAUGE;
  lv_obj_t *primary_value_label_{};
  lv_obj_t *primary_unit_label_{};
  lv_obj_t *secondary_value_label_{};
  lv_obj_t *secondary_unit_label_{};
  lv_obj_t *icon_label_{};
  lv_obj_t *name_label_{};
};

void TesseraSensorPair::setup() {
  add_tile("pair", [this]() { return new SensorPairTile(this); });
}

}  // namespace esphome::tessera_sensor_pair

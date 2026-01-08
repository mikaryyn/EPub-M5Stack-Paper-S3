#define _SCREEN_TOP_ 1
#include "viewers/screen_top.hpp"

#include "viewers/page.hpp"
#include "screen.hpp"

#include <sstream>

static std::string
ellipsize_to_width(Font & font, const std::string & txt, int16_t max_w, int8_t font_size)
{
  if (txt.empty()) return std::string();
  Dim dim;
  font.get_size(txt.c_str(), &dim, font_size);
  if (dim.width <= max_w) return txt;

  static constexpr const char * ell = "...";
  std::string base(txt);
  while (!base.empty()) {
    std::string candidate = base;
    if (candidate.size() > 1) {
      candidate.resize(candidate.size() - 1);
    }
    candidate.append(ell);
    font.get_size(candidate.c_str(), &dim, font_size);
    if (dim.width <= max_w) return candidate;
    base.resize(base.size() - 1);
  }
  return std::string(ell);
}

int16_t
ScreenTop::reserved_height()
{
  if (Screen::get_width() <= Screen::get_height()) return 0;
  Font * font = fonts.get(FONT);
  if (font == nullptr) return 40;
  const int16_t italic_idx = fonts.get_index(fonts.get_name(FONT), Fonts::FaceStyle::ITALIC);
  if (italic_idx != -1) {
    Font * italic_font = fonts.get(italic_idx);
    if (italic_font != nullptr) font = italic_font;
  }
  return (int16_t)(font->get_chars_height(FONT_SIZE) + 10);
}

void
ScreenTop::show(const char * title, bool show_title, int16_t page_nbr, int16_t page_count)
{
  if (Screen::get_width() <= Screen::get_height()) return;

  Page::Format fmt = {
      .line_height_factor =   1.0,
      .font_index         =  FONT,
      .font_size          = FONT_SIZE,
      .indent             =     0,
      .margin_left        =     0,
      .margin_right       =     0,
      .margin_top         =     0,
      .margin_bottom      =     0,
      .screen_left        =    10,
      .screen_right       =    14,
      .screen_top         =     0,
      .screen_bottom      =     0,
      .width              =     0,
      .height             =     0,
      .vertical_align     =     0,
      .trim               =  true,
      .pre                = false,
      .font_style         = Fonts::FaceStyle::NORMAL,
      .align              = CSS::Align::LEFT,
      .text_transform     = CSS::TextTransform::NONE,
      .display            = CSS::Display::INLINE
    };

  page.reset_font_index(fmt, Fonts::FaceStyle::ITALIC);
  Font * font = fonts.get(fmt.font_index);
  if (font == nullptr) return;

  page.set_limits(fmt);

  const int16_t bar_h = reserved_height();
  page.clear_region(Dim(Screen::get_width(), (uint16_t)bar_h), Pos(0, 0));

  const int16_t baseline = bar_h + font->get_descender_height(FONT_SIZE) - 2;

  std::string counter;
  Dim counter_dim{ 0, 0 };
  if ((page_nbr != -1) && (page_count != -1)) {
    std::ostringstream ostr;
    ostr << page_nbr + 1 << " / " << page_count;
    counter = ostr.str();
    font->get_size(counter.c_str(), &counter_dim, FONT_SIZE);
  }

  if (!counter.empty()) {
    fmt.align = CSS::Align::RIGHT;
    page.put_str_at(counter, Pos(Page::HORIZONTAL_CENTER, baseline), fmt);
  }

  if (show_title && title != nullptr) {
    const int16_t gap = 12;
    int16_t max_title_w = (int16_t)(Screen::get_width() - fmt.screen_left - fmt.screen_right);
    if (!counter.empty()) {
      max_title_w = (int16_t)(max_title_w - counter_dim.width - gap);
    }
    if (max_title_w < 0) max_title_w = 0;

    std::string title_str(title);
    title_str = ellipsize_to_width(*font, title_str, max_title_w, FONT_SIZE);

    fmt.align = CSS::Align::LEFT;
    page.put_str_at(title_str, Pos(fmt.screen_left, baseline), fmt);
  }
}

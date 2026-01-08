#pragma once

#include "global.hpp"
#include "models/font.hpp"
#include "viewers/page.hpp"

class ScreenTop
{
  public:
    static constexpr int16_t FONT      = 1;
    static constexpr int16_t FONT_SIZE = 9;

    static int16_t reserved_height();
    static void show(const char * title, bool show_title, int16_t page_nbr = -1, int16_t page_count = -1);

  private:
    static constexpr char const * TAG = "ScreenTop";
};

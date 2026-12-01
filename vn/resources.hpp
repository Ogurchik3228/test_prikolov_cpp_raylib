#pragma once
#include <cstddef>
#include <cstring>

enum class ResourceID {
    game_Audio_Music_Tambovskie_ogurchiki_ogg,
    game_Audio_Sound_ja_hochu_pitsy_ogg,
    game_Audio_Sound_kurlyk_zelenyi_slonik_ogg,
    game_Audio_Sound_pljun_mne_ogg,
    game_Audio_Sound_spasibo_kloun_ogg,
    game_Audio_Sound_tadzhikistan_ogg,
    game_Font_DOS_ttf,
    game_Pic_Bg_aldainbuilding_jpg,
    game_Pic_Bg_aldainhall_jpg,
    game_Pic_Bg_vr_room_avif,
    game_Pic_Bg_winter_city_avif,
    game_Pic_Bg_zo0_mine1_avif,
    game_Pic_Bg_zo0_mine2_avif,
    game_Pic_Bg_zo0_mine3_avif,
    game_Pic_Gui_window_icon_jpg,
    game_Pic_Gui_window_icon_png,
    game_scenario_dialogue_txt,
    COUNT
};

struct ResourceInfo {
    const char* path;
    const unsigned char* data;
    std::size_t size;
};
extern const unsigned char _binary_game_Audio_Music_Tambovskie_ogurchiki_ogg_start[];
extern const unsigned char _binary_game_Audio_Music_Tambovskie_ogurchiki_ogg_end[];
extern const unsigned char _binary_game_Audio_Sound_ja_hochu_pitsy_ogg_start[];
extern const unsigned char _binary_game_Audio_Sound_ja_hochu_pitsy_ogg_end[];
extern const unsigned char _binary_game_Audio_Sound_kurlyk_zelenyi_slonik_ogg_start[];
extern const unsigned char _binary_game_Audio_Sound_kurlyk_zelenyi_slonik_ogg_end[];
extern const unsigned char _binary_game_Audio_Sound_pljun_mne_ogg_start[];
extern const unsigned char _binary_game_Audio_Sound_pljun_mne_ogg_end[];
extern const unsigned char _binary_game_Audio_Sound_spasibo_kloun_ogg_start[];
extern const unsigned char _binary_game_Audio_Sound_spasibo_kloun_ogg_end[];
extern const unsigned char _binary_game_Audio_Sound_tadzhikistan_ogg_start[];
extern const unsigned char _binary_game_Audio_Sound_tadzhikistan_ogg_end[];
extern const unsigned char _binary_game_Font_DOS_ttf_start[];
extern const unsigned char _binary_game_Font_DOS_ttf_end[];
extern const unsigned char _binary_game_Pic_Bg_aldainbuilding_jpg_start[];
extern const unsigned char _binary_game_Pic_Bg_aldainbuilding_jpg_end[];
extern const unsigned char _binary_game_Pic_Bg_aldainhall_jpg_start[];
extern const unsigned char _binary_game_Pic_Bg_aldainhall_jpg_end[];
extern const unsigned char _binary_game_Pic_Bg_vr_room_avif_start[];
extern const unsigned char _binary_game_Pic_Bg_vr_room_avif_end[];
extern const unsigned char _binary_game_Pic_Bg_winter_city_avif_start[];
extern const unsigned char _binary_game_Pic_Bg_winter_city_avif_end[];
extern const unsigned char _binary_game_Pic_Bg_zo0_mine1_avif_start[];
extern const unsigned char _binary_game_Pic_Bg_zo0_mine1_avif_end[];
extern const unsigned char _binary_game_Pic_Bg_zo0_mine2_avif_start[];
extern const unsigned char _binary_game_Pic_Bg_zo0_mine2_avif_end[];
extern const unsigned char _binary_game_Pic_Bg_zo0_mine3_avif_start[];
extern const unsigned char _binary_game_Pic_Bg_zo0_mine3_avif_end[];
extern const unsigned char _binary_game_Pic_Gui_window_icon_jpg_start[];
extern const unsigned char _binary_game_Pic_Gui_window_icon_jpg_end[];
extern const unsigned char _binary_game_Pic_Gui_window_icon_png_start[];
extern const unsigned char _binary_game_Pic_Gui_window_icon_png_end[];
extern const unsigned char _binary_game_scenario_dialogue_txt_start[];
extern const unsigned char _binary_game_scenario_dialogue_txt_end[];
inline const ResourceInfo* get_resource(const char* path) {
    static const ResourceInfo res_array[] = {
        {"game/Audio/Music/Tambovskie_ogurchiki.ogg", _binary_game_Audio_Music_Tambovskie_ogurchiki_ogg_start, static_cast<std::size_t>(_binary_game_Audio_Music_Tambovskie_ogurchiki_ogg_end - _binary_game_Audio_Music_Tambovskie_ogurchiki_ogg_start)},
        {"game/Audio/Sound/ja_hochu_pitsy.ogg", _binary_game_Audio_Sound_ja_hochu_pitsy_ogg_start, static_cast<std::size_t>(_binary_game_Audio_Sound_ja_hochu_pitsy_ogg_end - _binary_game_Audio_Sound_ja_hochu_pitsy_ogg_start)},
        {"game/Audio/Sound/kurlyk_zelenyi_slonik.ogg", _binary_game_Audio_Sound_kurlyk_zelenyi_slonik_ogg_start, static_cast<std::size_t>(_binary_game_Audio_Sound_kurlyk_zelenyi_slonik_ogg_end - _binary_game_Audio_Sound_kurlyk_zelenyi_slonik_ogg_start)},
        {"game/Audio/Sound/pljun_mne.ogg", _binary_game_Audio_Sound_pljun_mne_ogg_start, static_cast<std::size_t>(_binary_game_Audio_Sound_pljun_mne_ogg_end - _binary_game_Audio_Sound_pljun_mne_ogg_start)},
        {"game/Audio/Sound/spasibo_kloun.ogg", _binary_game_Audio_Sound_spasibo_kloun_ogg_start, static_cast<std::size_t>(_binary_game_Audio_Sound_spasibo_kloun_ogg_end - _binary_game_Audio_Sound_spasibo_kloun_ogg_start)},
        {"game/Audio/Sound/tadzhikistan.ogg", _binary_game_Audio_Sound_tadzhikistan_ogg_start, static_cast<std::size_t>(_binary_game_Audio_Sound_tadzhikistan_ogg_end - _binary_game_Audio_Sound_tadzhikistan_ogg_start)},
        {"game/Font/DOS.ttf", _binary_game_Font_DOS_ttf_start, static_cast<std::size_t>(_binary_game_Font_DOS_ttf_end - _binary_game_Font_DOS_ttf_start)},
        {"game/Pic/Bg/aldainbuilding.jpg", _binary_game_Pic_Bg_aldainbuilding_jpg_start, static_cast<std::size_t>(_binary_game_Pic_Bg_aldainbuilding_jpg_end - _binary_game_Pic_Bg_aldainbuilding_jpg_start)},
        {"game/Pic/Bg/aldainhall.jpg", _binary_game_Pic_Bg_aldainhall_jpg_start, static_cast<std::size_t>(_binary_game_Pic_Bg_aldainhall_jpg_end - _binary_game_Pic_Bg_aldainhall_jpg_start)},
        {"game/Pic/Bg/vr_room.avif", _binary_game_Pic_Bg_vr_room_avif_start, static_cast<std::size_t>(_binary_game_Pic_Bg_vr_room_avif_end - _binary_game_Pic_Bg_vr_room_avif_start)},
        {"game/Pic/Bg/winter_city.avif", _binary_game_Pic_Bg_winter_city_avif_start, static_cast<std::size_t>(_binary_game_Pic_Bg_winter_city_avif_end - _binary_game_Pic_Bg_winter_city_avif_start)},
        {"game/Pic/Bg/zo0_mine1.avif", _binary_game_Pic_Bg_zo0_mine1_avif_start, static_cast<std::size_t>(_binary_game_Pic_Bg_zo0_mine1_avif_end - _binary_game_Pic_Bg_zo0_mine1_avif_start)},
        {"game/Pic/Bg/zo0_mine2.avif", _binary_game_Pic_Bg_zo0_mine2_avif_start, static_cast<std::size_t>(_binary_game_Pic_Bg_zo0_mine2_avif_end - _binary_game_Pic_Bg_zo0_mine2_avif_start)},
        {"game/Pic/Bg/zo0_mine3.avif", _binary_game_Pic_Bg_zo0_mine3_avif_start, static_cast<std::size_t>(_binary_game_Pic_Bg_zo0_mine3_avif_end - _binary_game_Pic_Bg_zo0_mine3_avif_start)},
        {"game/Pic/Gui/window_icon.jpg", _binary_game_Pic_Gui_window_icon_jpg_start, static_cast<std::size_t>(_binary_game_Pic_Gui_window_icon_jpg_end - _binary_game_Pic_Gui_window_icon_jpg_start)},
        {"game/Pic/Gui/window_icon.png", _binary_game_Pic_Gui_window_icon_png_start, static_cast<std::size_t>(_binary_game_Pic_Gui_window_icon_png_end - _binary_game_Pic_Gui_window_icon_png_start)},
        {"game/scenario/dialogue.txt", _binary_game_scenario_dialogue_txt_start, static_cast<std::size_t>(_binary_game_scenario_dialogue_txt_end - _binary_game_scenario_dialogue_txt_start)},
    };
    for (std::size_t i = 0; i < 17; i++) if (std::strcmp(res_array[i].path, path) == 0) return &res_array[i];
    return nullptr;}
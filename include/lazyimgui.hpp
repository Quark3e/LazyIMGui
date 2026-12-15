#pragma once
#ifndef HPP__LIB_lazyimgui
#define HPP__LIB_lazyimgui

#include "lazyimgui_includes.hpp"

#include "Pos2d.hpp"


#ifndef DEFAULT_WIN_WIDTH
#define DEFAULT_WIN_WIDTH   1080
#endif
#ifndef DEFAULT_WIN_HEIGHT
#define DEFAULT_WIN_HEIGHT  810
#endif


namespace GUINC {
    
    struct type_fontItem {
        std::string font_name;
        std::filesystem::path font_path;
        ImFont* font_ptr;
    };
    
    /**
     * @brief Check if a cursor's coordinate position is located within/inside a bounding box with it's opposite corners given
     * 
     * @param cursorPos 2d space coordinate of the cursor position
     * @param cornerA 2d space coordinate of the bounding boxes corner located opposite to the other corner arg.
     * @param cornerB 2d space coordinate of the bounding boxes corner located opposite to the other corner arg.
     * @param includeEdge whether to include the edge of the bounding box when checking if cursorPos is in bounding box region.
     * @return true if the cursorPos 2d coordinate is located withing the bounding box.
     * @return false if the cursorPos is not located withing the bounding box.
     */
    bool inRegion(ImVec2 cursorPos, ImVec2 cornerA, ImVec2 cornerB, bool includeEdge=true);

    template<typename _VAR>
    inline ImVec2 toImVec2(Pos2d<_VAR> toConv) {
        return ImVec2(float(toConv.x), float(toConv.y));
    }

    inline Pos2d<float> toPos2d(ImVec2 toConv) {
        return Pos2d<float>(toConv.x, toConv.y);
    }

    inline ImVec2 win_dim{DEFAULT_WIN_WIDTH, DEFAULT_WIN_HEIGHT};
    inline ImVec2 win_dim_minimum{480, 640};

    inline std::string window_label{"LazyImGUI Window"};

    inline int allegro_window_flags{ALLEGRO_RESIZABLE | ALLEGRO_FRAMELESS};
    
    using uDefType_callbackFunc_resize = std::function<void(ImVec2)>;

    using uDefType_callbackFunc_exit = std::function<void()>;

    class lazyimgui {
    public:
        ALLEGRO_DISPLAY*        __display = nullptr;
        ALLEGRO_EVENT_QUEUE*    __queue;

        bool winResized{true};
    private:

        bool __frameStarted = false;
        bool __init = false;
        bool __running = false;

    public:
        // lazyimgui() = default;
        ImGuiWindowFlags winFlags_main = 
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoTitleBar | 
            ImGuiWindowFlags_NoBringToFrontOnFocus | 
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoBackground
        ;
    
        lazyimgui(bool _init=true, size_t _width=DEFAULT_WIN_WIDTH, size_t _height=DEFAULT_WIN_HEIGHT);
        ~lazyimgui();
    
        bool init();
        
        int newFrame();
        void endFrame();

        const bool running();

        ImDrawList* draw();

        void exit();

        uDefType_callbackFunc_resize callbackFunc_resize;
        uDefType_callbackFunc_exit callbackFunc_exit;

        ImVec4 clear_color = ImVec4(0.20f, 0.20f, 0.2f, 0.88f);

        bool driverLoopFirstIteration{true};
        
        size_t loadFont(std::filesystem::path _fontPath, float size_pixels = (0.0f), const ImFontConfig *font_cfg = (const ImFontConfig *)0, const ImWchar *glyph_ranges = (const ImWchar *)0);
        std::vector<type_fontItem> loadedFonts;
        size_t selectedFontIdx{std::string::npos};
    };
    
    inline std::atomic<bool> resize_called{false};

    inline size_t driverLoopCnt = 0;
    inline size_t driverLoopCntLim = 2;

    #ifdef _WIN32

    // using uDefType_win32ResizeCallback = std::function<bool(ALLEGRO_DISPLAY*, UINT, WPARAM, LPARAM, LRESULT*, void*)>;
    using uDefType_win32ResizeCallback = bool(*)(ALLEGRO_DISPLAY*, UINT, WPARAM, LPARAM, LRESULT*, void*);
    // inline uDefType_win32ResizeCallback callback_win32Resize;
    inline uDefType_win32ResizeCallback callback_win32Resize;

    #endif //_WIN32
     

} // namespace imGUINC



#endif // HPP__LIB_lazyimgui
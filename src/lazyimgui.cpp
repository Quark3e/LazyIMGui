
#include "lazyimgui.hpp"


bool GUINC::inRegion(ImVec2 cursorPos, ImVec2 cornerA, ImVec2 cornerB, bool includeEdge) {
    if(cornerA.x==cornerB.x && cornerA.y==cornerB.y) throw std::invalid_argument("GUINC::inRegion(ImVec2, ImVec2, ImVec2) the coordinates of the corner's can't be the exact same.");
    ///cornerA will hold minimum values and cornerB will hold maximum values
    if(cornerA.x>cornerB.x) {
        float temp = cornerA.x;
        cornerA.x = cornerB.x;
        cornerB.x = temp;
    }
    if(cornerA.y>cornerB.y) {
        float temp = cornerA.y;
        cornerA.y = cornerB.y;
        cornerB.y = temp;
    }

    
    if(includeEdge) {
        if(cursorPos.x >= cornerA.x && cursorPos.x <= cornerB.x && cursorPos.y >= cornerA.y && cursorPos.y <= cornerB.y) return true;
        else return false;
    }
    else {
        if(cursorPos.x >  cornerA.x && cursorPos.x <  cornerB.x && cursorPos.y >  cornerA.y && cursorPos.y <  cornerB.y) return true;
        else return false;
    }
}


GUINC::lazyimgui::lazyimgui(bool _init, size_t _width, size_t _height) {
    if(__init) throw std::runtime_error("ERROR: lazyimgui(bool) this library instance is already initialised.");
    
    GUINC::win_dim[0] = _width;
    GUINC::win_dim[1] = _height;

    if(_init) this->init();
}
GUINC::lazyimgui::~lazyimgui() {
    if(!__init) return;

    ImGui_ImplAllegro5_Shutdown();
    ImGui::DestroyContext();
    al_destroy_event_queue(__queue);
    al_destroy_display(__display);

    __running = false;
    if(callbackFunc_exit) callbackFunc_exit();
}

bool GUINC::lazyimgui::init() {
    if(__init) {
        std::cout << "GUINC::lazyimgui::init(): WARNING: member function 'init()' is called when this class instance has already been initialised." << std::endl;
        return true;
    }

    al_init();
    al_install_keyboard();
    al_install_mouse();
    al_init_primitives_addon();
    al_init_image_addon();
    // al_set_new_display_flags(ALLEGRO_RESIZABLE);
    al_set_new_display_flags(GUINC::allegro_window_flags);
    al_set_new_display_option(ALLEGRO_VSYNC, 2, ALLEGRO_SUGGEST); // 2 = Force VSync off
    
    this->__display = al_create_display(win_dim.x, win_dim.y);
    #ifdef _WIN32
    if(GUINC::allegro_window_flags & ALLEGRO_FRAMELESS) {
        /// Prevent the program window from dissappearing from taskbar when not focused.

        HWND hwnd = al_get_win_window_handle(__display);
        LONG_PTR ex_style = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
        
        // Temporarily hide the window so Windows Shell resets its taskbar state
        ShowWindow(hwnd, SW_HIDE);
        
        // Force taskbar presence even when unfocused, and remove toolwindow flag if set
        ex_style = (ex_style | WS_EX_APPWINDOW) & ~WS_EX_TOOLWINDOW;
        SetWindowLongPtr(hwnd, GWL_EXSTYLE, ex_style);

        // Notify Windows of the frame/style change
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);


        // Re-show the window to trigger taskbar registration immediately
        ShowWindow(hwnd, SW_SHOW);
        SetForegroundWindow(hwnd);

    }
    if(callback_win32Resize) {
        al_win_add_window_callback(this->__display, callback_win32Resize, nullptr);
    }
    // if(callback_win32Resize) {
    //     al_win_add_window_callback(this->__display,
    //         [](ALLEGRO_DISPLAY* display, UINT message, WPARAM wparam, LPARAM lparam,
    //            LRESULT* result, void* userdata) -> bool {
    //             auto& callback = *static_cast<GUINC::uDefType_win32ResizeCallback*>(userdata);
    //             return callback(display, message, wparam, lparam, result, nullptr);
    //         },
    //         &callback_win32Resize);
    // }
    #endif
    al_set_window_title(this->__display, window_label.c_str());
    this->__queue = al_create_event_queue();
    al_register_event_source(__queue, al_get_display_event_source(__display));
    al_register_event_source(__queue, al_get_keyboard_event_source());
    al_register_event_source(__queue, al_get_mouse_event_source());

    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    loadedFonts.push_back({"ProggyClean.ttf", "", ImGui::GetIO().Fonts->AddFontDefault()});
    this->selectedFontIdx = 0;

    ImGui_ImplAllegro5_Init(__display);

    __running = true;
    __init = true;
    return __init;
}


int GUINC::lazyimgui::newFrame() {
    if(!__init)         throw std::runtime_error("ERROR: newFrame called when library hasn't been initialised.");
    if(__frameStarted)  throw std::runtime_error("ERROR: a frame hasn't been called to end before trying to set a new frame.");
    if(!__running)      throw std::runtime_error("ERROR: the library is not running before newFrame is called. Likely the window has been closed.");

    winResized = false;
    ALLEGRO_EVENT al_event;
    while(al_get_next_event(__queue, &al_event)) {
        ImGui_ImplAllegro5_ProcessEvent(&al_event);
        if(al_event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            __running = false;
            if(callbackFunc_exit) callbackFunc_exit();
            return 1;
        }
        if(al_event.type == ALLEGRO_EVENT_DISPLAY_RESIZE) {
            ImGui_ImplAllegro5_InvalidateDeviceObjects();
            al_acknowledge_resize(__display);
            ImGui_ImplAllegro5_CreateDeviceObjects();
            win_dim = ImVec2(al_get_display_width(__display), al_get_display_height(__display));
            winResized = true;
            if(callbackFunc_resize) callbackFunc_resize(win_dim);
        }
    }
    if(resize_called.load()) {
        resize_called = false;
    
        ImGui_ImplAllegro5_InvalidateDeviceObjects();
        al_acknowledge_resize(__display);
        ImGui_ImplAllegro5_CreateDeviceObjects();
        win_dim = ImVec2(al_get_display_width(__display), al_get_display_height(__display));
        winResized = true;
        if(callbackFunc_resize) callbackFunc_resize(win_dim);
    }


    ImGui_ImplAllegro5_NewFrame();

    static size_t prevSelectedFontIdx{std::string::npos};
    if(prevSelectedFontIdx != selectedFontIdx) {
        ImGui::GetIO().FontDefault = loadedFonts.at(selectedFontIdx).font_ptr;
        prevSelectedFontIdx = selectedFontIdx;
    }

    ImGui::NewFrame();


    // ImGui::SetNextWindowSizeConstraints(win_dim, win_dim);
    // ImGui::Begin("Main", NULL, winFlags_main);
    // ImGui::SetWindowPos(ImVec2(0, 0));

    if(winResized && callbackFunc_resize) callbackFunc_resize(win_dim);

    __running = true;
    __frameStarted = true;
    return 0;
}
void GUINC::lazyimgui::endFrame() {
    if(!__init)         throw std::runtime_error("ERROR: newFrame called when library hasn't been initialised.");
    if(!__frameStarted) throw std::runtime_error("ERROR: a new frame hasn't been started before calling to end it.");
    // if(!__running)      throw std::runtime_error("ERROR: the library is not running before endFrame is called. Likely the window has been closed.");

    ImGuiIO io = ImGui::GetIO();
    
    // ImGui::SetCursorPos(ImVec2(10, win_dim[1]-25-ImGui::GetTextLineHeightWithSpacing()*1));
    // ImGui::Text("Mouse pos: x:%3.1f y:%3.1f", io.MousePos.x, io.MousePos.y);
    // ImGui::SetCursorPosX(10);
    // ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f/io.Framerate, io.Framerate);
    // ImGui::End();

    ImGui::Render();
    al_clear_to_color(al_map_rgba_f(clear_color.x*clear_color.w, clear_color.y*clear_color.w, clear_color.z*clear_color.w, clear_color.w));
    ImGui_ImplAllegro5_RenderDrawData(ImGui::GetDrawData());
    al_flip_display();

    __frameStarted = false;
}

const bool GUINC::lazyimgui::running() {
    return __running;
}

ImDrawList* GUINC::lazyimgui::draw() {
    if(!__init)         throw std::runtime_error("ERROR: newFrame called when library hasn't been initialised.");
    if(!__frameStarted) throw std::runtime_error("ERROR: a frame hasn't been started before trying to draw.");
    if(!__running)      throw std::runtime_error("ERROR: the library is not running before newFrame is called. Likely the window has been closed.");

    return ImGui::GetWindowDrawList();
}

void GUINC::lazyimgui::exit() {
    if(callbackFunc_exit) callbackFunc_exit();
    __running = false;
}

size_t GUINC::lazyimgui::loadFont(std::filesystem::path _fontPath, float size_pixels, const ImFontConfig *font_cfg, const ImWchar *glyph_ranges) {
    if(!this->__init) throw std::logic_error("cannot call to load fonts without initialising class instance.");
    if(!std::filesystem::exists(_fontPath)) {
        throw std::invalid_argument(std::string("invalid _fontPath \"")+_fontPath.u8string()+"\"");
    }
    
    std::string pathStr = _fontPath.string();
    ImGuiIO& io = ImGui::GetIO();
    
    type_fontItem fontItem;
    fontItem.font_path = _fontPath;
    fontItem.font_ptr = io.Fonts->AddFontFromFileTTF(pathStr.c_str(), size_pixels, font_cfg, glyph_ranges);
    if(fontItem.font_ptr==nullptr || !fontItem.font_ptr->IsLoaded()) throw std::runtime_error(std::string("invalid font. Failed to load the file \"")+pathStr+"\"");

    size_t slashPos_fw = pathStr.rfind('/');
    size_t slashPos_bw = pathStr.rfind('\\');
    if(slashPos_fw==std::string::npos) slashPos_fw = 0;
    if(slashPos_bw==std::string::npos) slashPos_bw = 0;
    fontItem.font_name = pathStr.substr((slashPos_bw>slashPos_fw? slashPos_bw : slashPos_fw));

    loadedFonts.push_back(fontItem);

    return loadedFonts.size();
}



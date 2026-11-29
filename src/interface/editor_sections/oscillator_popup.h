/* VialSynth: the oscillators' mode popups (curve editors and table settings) live in a window of their own, always
 * on top, like the skin editor. The window holds a small interface of its own with its own OpenGL context, and
 * editors of its own, that read and write the same parameters as the main window. */

#pragma once

#include "JuceHeader.h"

#include "full_interface.h"
#include "synth_gui_interface.h"
#include "synth_slider.h"
#include "modulation_meter.h"
#include "open_gl_multi_quad.h"

class PopupModulationOverlay;

class OscillatorPopupInterface : public FullInterface, public SynthGuiInterface, private Timer {
  public:
    // kinds as in FullInterface::showOscillatorWarpEditor: 0-2 curve editors, 3 spectral table, 4 distort table.
    OscillatorPopupInterface(SynthGuiInterface* main, vital::SoundEngine* engine, int oscillator, int kind,
                             const vital::output_map& mono_modulations, const vital::output_map& poly_modulations,
                             const Skin& skin);
    ~OscillatorPopupInterface() override;

    static String titleFor(int oscillator, int kind);

    // Modulation drags that end over a popup window: the slider of a popup under a screen point. over_popup says the
    // point is over one of these windows at all (even if no slider is there).
    static SynthSlider* sliderAtScreenPoint(Point<int> screen_point, bool& over_popup);

    // Set by the modulation manager while a source is dragged, so the popups can mark where it can go.
    static void setModulationDragActive(bool active) { modulation_drag_active_ = active; }
    static bool isModulationDragActive() { return modulation_drag_active_; }
    // Whether any of these windows is open. Opening or entering one moves the keyboard focus out of the main
    // window, which must not end a modulation drag or forget the selected modulation source.
    static bool anyOpen() { return open_count_ > 0; }
    static Rectangle<int> defaultSize(int kind);

    void setCloseCallback(std::function<void()> callback) { close_callback_ = callback; }

    // The main window's interface, which owns the wavetable editors of the oscillators' tables: this window only
    // shows them, so loading, naming and saving a table go through it.
    void setTableHost(FullInterface* host) { table_host_ = host; }
    void tableLoadFile(int slot, const File& file) override { if (table_host_) table_host_->tableLoadFile(slot, file); }
    std::string tableName(int slot) override { return table_host_ ? table_host_->tableName(slot) : std::string(); }
    void tableSave(int slot) override { if (table_host_) table_host_->tableSave(slot); }

    void paintBackground(Graphics& g) override;
    void resized() override;
    void parentHierarchyChanged() override { SynthSection::parentHierarchyChanged(); }
    void newOpenGLContextCreated() override;
    void renderOpenGL() override;
    void openGLContextClosing() override;

    void timerCallback() override;
    void refreshLayout();

  private:
    void redoPopupBackground();
    void syncValues();

    SynthGuiInterface* main_;
    FullInterface* table_host_ = nullptr;
    std::function<void()> close_callback_;
    std::unique_ptr<SynthSection> content_;
    std::unique_ptr<SynthSlider> amount_slider_;
    std::unique_ptr<PopupModulationOverlay> modulation_overlay_;
    static std::atomic<bool> modulation_drag_active_;
    static std::atomic<int> open_count_;
    int kind_;
    std::map<std::string, float> last_values_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OscillatorPopupInterface)
};

class OscillatorPopupWindow : public DocumentWindow {
  public:
    OscillatorPopupWindow(const String& title, OscillatorPopupInterface* content);
    ~OscillatorPopupWindow() override = default;

    void closeButtonPressed() override { delete this; }
};

// The sliders that only the popup windows have (the details of the oscillators' spectral modes and table settings),
// as hidden stand-ins in the main window. The modulation manager only knows the sliders of the main window; with
// these it can map a source to them when it is dropped on the real slider in a popup.
class ModulationProxySection : public SynthSection {
  public:
    ModulationProxySection(const vital::output_map& mono_modulations,
                           const std::map<std::string, SynthSlider*>& existing);

    void resized() override;

  private:
    std::vector<std::unique_ptr<SynthSlider>> proxies_;
};

// The modulation cues of a popup window: meters on modulated sliders and highlights while a source is dragged.
class PopupModulationOverlay : public SynthSection, private Timer {
  public:
    PopupModulationOverlay(const std::map<std::string, SynthSlider*>& sliders,
                           const vital::output_map& mono_modulations, const vital::output_map& poly_modulations);
    ~PopupModulationOverlay() override;

    void resized() override;
    void paint(Graphics&) override { }
    void paintBackground(Graphics&) override { }
    void initOpenGlComponents(OpenGlWrapper& open_gl) override;
    void renderOpenGlComponents(OpenGlWrapper& open_gl, bool animate) override;
    void destroyOpenGlComponents(OpenGlWrapper& open_gl) override;

  private:
    struct Entry {
      SynthSlider* slider = nullptr;
      std::unique_ptr<ModulationMeter> meter;
      bool rotary = true;
      int index = 0;
    };

    void timerCallback() override;

    std::vector<Entry> entries_;
    std::unique_ptr<OpenGlMultiQuad> rotary_meters_, linear_meters_, rotary_destinations_, linear_destinations_;
};

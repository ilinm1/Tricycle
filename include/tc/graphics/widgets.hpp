#pragma once

#include "tc/misc/events.hpp"
#include "tc/misc/serializer.hpp"
#include "graphics.hpp"
#include "input_events.hpp"
#include "layer.hpp"

namespace Tcg = Tc::Graphics;

#define _RESOLVE_WIDGETS(x) if (!FindWidget(STRINGIFY(x), reinterpret_cast<void**>(&x))) throw std::runtime_error("Widget '" STRINGIFY(x) "' not found.");

//helper macro for resolving widgets from a JSON file, widget names should match names in the file
#define RESOLVE_WIDGETS(...) MAP(_RESOLVE_WIDGETS, __VA_ARGS__)

namespace Tc::Graphics::Widgets
{
    struct WidgetLayer;

    struct Widget : Subscriber, Tc::Serializer::Serializable
    {
        Vec2 Position;
        Vec2 Dimensions;
        std::string Name; //used by UI code to access widgets after serialization
        WidgetLayer* Parent = nullptr;

        TCS_FIELD_INFO(Widget, Position, Dimensions, Name);

        Widget();

        Widget(Vec2 position, Vec2 dimensions, std::string name);

        virtual void Draw();
    };

    struct WidgetLayer : Layer
    {
        std::vector<Widget*> Widgets;

        WidgetLayer(bool isWorldSpace = false, unsigned int primitiveType = GL_TRIANGLES, unsigned int drawingHeight = TCG_HEIGHT_MIN, size_t renderingDataSize = 256);

        void AddWidget(Widget* widgetPtr);

        void RemoveWidget(Widget* widgetPtr);

        //sets 'Parent' field of all widgets to null and clears 'Widgets'
        //if 'free' is set widgets will be deleted
        void ClearWidgets(bool free = false);

        //finds a widget with a matching name, returns true and sets 'widgetPtr' if such a widget exists
        bool FindWidget(std::string name, void** widgetPtr);

        void LoadJson(Tc::Json::JsonValue json);

        void Draw() override;
    };

    //todo: 'CenterText' is behaving strangely
    struct TextField : Widget
    {
        std::string Text;
        BitmapFont Font;
        bool CenterText;
        bool Multiline;
        float TextScale;

        Texture BaseTexture;
        Color BaseColor;
        Color TextColor;

        std::vector<Vec2> GlyphPositions;

        TCS_FIELD_INFO(TextField, Position, Dimensions, Name, Text, Font, CenterText, Multiline, TextScale, BaseTexture, BaseColor, TextColor);

        TextField();

        //'scale' sets line height if text is multiline, otherwise it's equal to field's height multiplied by the scale
        //if 'multiline' is set line can be split by newline characters
        TextField(
            Vec2 position,
            Vec2 dimensions,
            std::string text,
            BitmapFont font,
            float scale = 1.0f,
            bool centerText = true,
            bool multiline = false,
            Texture texture = Texture{},
            Color color = COLOR_TRANSPARENT,
            Color textColor = COLOR_WHITE);

        void Draw() override;
    };

    struct Button : TextField
    {
        //these colors override the TextField's 'TextColor' and 'BaseColor'
        Color DefaultColor; //color of the button's base
        Color DefaultTextColor;
        Color PressedColor; //color of the button's base when it's pressed
        Color PressedTextColor;

        EventHandler<Tcg::MousePressEvent> Handler; //return value of the handler tells if the button is currently pressed
        bool Pressed = false;

        TCS_FIELD_INFO(Button, Position, Dimensions, Name, Text, Font, CenterText, Multiline, TextScale, BaseTexture, DefaultColor, DefaultTextColor, PressedColor, PressedTextColor);

        Button();

        //'handler' is called when button is pressed and should return whether the press had actually occured to update button's appearance
        Button(
            Vec2 position,
            Vec2 dimensions,
            EventHandler<MousePressEvent> handler,
            std::string text,
            BitmapFont font,
            Color color = COLOR_WHITE,
            Color textColor = COLOR_BLACK,
            Color pressedColor = COLOR_GREY,
            Color pressedTextColor = COLOR_BLACK,
            Texture texture = Texture {},
            bool centerText = true);

        static bool OnMousePress(MousePressEvent& ev, void* data);

        char* Deserialize(const char* data) override;

        void DeserializeJson(const Tcj::JsonValue& json) override;
    };

    struct InputField : TextField
    {
        std::basic_string<unsigned int> Input;
        std::string Hint;
        static std::wstring_convert<std::codecvt_utf8<unsigned int>, unsigned int> Utf32Converter;

        //these colors override the TextField's 'TextColor'
        Color DefaultTextColor;
        Color HintTextColor;

        unsigned int CursorPosition;
        float CursorBlinkPeriod; //in seconds
        std::chrono::time_point<std::chrono::steady_clock> LastBlink;

        bool InFocus;
        bool CursorVisible;

        TCS_FIELD_INFO(InputField, Position, Dimensions, Name, Text, Font, CenterText, Multiline, TextScale, BaseTexture, BaseColor, Hint, DefaultTextColor, HintTextColor, CursorBlinkPeriod);

        InputField();

        InputField(Vec2 position,
                   Vec2 dimensions,
                   std::string text,
                   std::string hint,
                   BitmapFont font,
                   float scale = 0.0f,
                   bool multiline = false,
                   Texture texture = Texture{},
                   Color color = COLOR_WHITE,
                   Color textColor = COLOR_BLACK,
                   Color hintColor = COLOR_GREY,
                   float blinkPeriod = 0.5f);

        void UpdateText();

        Vec2 GetOffset(unsigned int index);

        unsigned int GetIndex(Vec2 offset);

        static bool OnMousePress(MousePressEvent& ev, void* data);

        static bool OnCharacterReceived(CharacterEvent& ev, void* data);

        static bool OnKeyPress(KeyPressEvent& ev, void* data);

        void Draw() override;
    };

    inline std::wstring_convert<std::codecvt_utf8<unsigned int>, unsigned int> InputField::Utf32Converter = {};

    struct Slider : Widget
    {
        float Value;
        float MinValue;
        float MaxValue;
        float Step;

        BitmapFont Font;
        Color SliderColor;
        Color BaseColor;
        Texture SliderTexture;
        Texture BaseTexture;

        float SliderWidth; //width of the draggable square in meters/NDC units
        float RelativeTextSize; //text's height relative to the widget height, i.e. if this is set to 0.5 then half of the widget will be occupied by the slider and the other half by text underneath
        unsigned int StepsToDraw;
        
        bool Dragging = false;

        TCS_FIELD_INFO(Slider, Position, Dimensions, Name, Value, MinValue, MaxValue, Step, Font, SliderColor, BaseColor, SliderTexture, BaseTexture, SliderWidth, RelativeTextSize, StepsToDraw);

        Slider();

        Slider(
            Vec2 position,
            Vec2 dimensions,
            float value,
            float minValue,
            float maxValue,
            float step,
            float sliderWidth,
            BitmapFont font,
            Color sliderColor = COLOR_WHITE,
            Color baseColor = COLOR_GREY,
            Texture sliderTexture = Texture{},
            Texture baseTexture = Texture{},
            float relativeTextSize = 0.5f,
            unsigned int stepsToDraw = 3);

        Vec2 GetSliderBasePosition();

        Vec2 ValueToPosition(float value);

        float PositionToValue(Vec2 pos);

        static bool OnMousePress(MousePressEvent& ev, void* data);

        static bool OnScroll(ScrollEvent& ev, void* data);

        void Draw() override;
    };
}

TCS_TYPE_NAME(Tc::Graphics::Widgets::Widget);
TCS_TYPE_NAME(Tc::Graphics::Widgets::TextField);
TCS_TYPE_NAME(Tc::Graphics::Widgets::Button);
TCS_TYPE_NAME(Tc::Graphics::Widgets::InputField);
TCS_TYPE_NAME(Tc::Graphics::Widgets::Slider);

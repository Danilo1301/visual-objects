#pragma once

#include "aml-psdk/gta_base/Vector.h"
#include <functional>
#include <string>
#include <vector>

struct GameEntity {
  void *ptr;
  int ref;
};

template <typename... Args> class IEventListener {
public:
  using Callback = std::function<void(Args...)>;

  virtual ~IEventListener() = default;

  virtual void Add(const Callback &cb) = 0;
  virtual void Emit(Args... args) = 0;

  virtual int GetListenersCount() = 0;
};

enum MenuFontAlignment : unsigned char {
  ALIGN_CENTER,
  ALIGN_LEFT,
  ALIGN_RIGHT
};

enum MenuFontStyle : unsigned char {
  FONT_GOTHIC,
  FONT_SUBTITLES,
  FONT_MENU,
  FONT_PRICEDOWN
};

class MenuColor {
public:
  unsigned char r = 0;
  unsigned char g = 0;
  unsigned char b = 0;
  unsigned char a = 0;

  MenuColor() {}

  MenuColor(unsigned char r, unsigned char g, unsigned char b) {
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = 255;
  }

  MenuColor(unsigned char r, unsigned char g, unsigned char b,
            unsigned char a) {
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
  }
};

struct IFont {
public:
  float size = 1.0f;
  MenuFontAlignment align = MenuFontAlignment::ALIGN_LEFT;
  MenuFontStyle style = MenuFontStyle::FONT_SUBTITLES;
  MenuColor color = MenuColor(255, 255, 255);
  MenuColor clickedColor = MenuColor(0, 0, 0);
};

class IMenuItem {
public:
  IEventListener<> *onValueChange;

  virtual bool GetBoolValue() = 0;
};

class IWindow {
public:
  std::string title = "Titulo";
  std::string subTitle = "";
  float width = 800;

  virtual IMenuItem *AddCheckbox(std::string text, bool *pValue) = 0;
  virtual IMenuItem *AddFloatOptions(std::string text, float *pValue, float min,
                                     float max, float step) = 0;

  IEventListener<> *onClose;
};

struct MenuMargin {
  float top = 0;
  float left = 0;
  float bottom = 0;
  float right = 0;
};

enum class HorizontalAlign { Left = 0, Middle, Right };

enum class VerticalAlign { Top = 0, Middle, Bottom };

/*
export class IStyle
{
    public fillHorizontal: boolean = false;
    public fillVertical: boolean = false;
    public horizontalAlign = HorizontalAlign.Left;
    public verticalAlign = VerticalAlign.Top;
    public drawBackground: boolean = true;
    public backgroundColor: MenuColor = new MenuColor(255, 255, 255, 120);
    public padding: MenuMargin = new MenuMargin();
    public pivot = new CVector2D(-1, -1);

    public textHorizontalAlign = HorizontalAlign.Left;
    public textVerticalAlign = VerticalAlign.Top;
}

*/

class IStyle {
public:
  bool fillHorizontal = false;
  bool fillVertical = false;

  HorizontalAlign horizontalAlign = HorizontalAlign::Left;
  VerticalAlign verticalAlign = VerticalAlign::Top;

  bool drawBackground = true;
  MenuColor backgroundColor = MenuColor(255, 255, 255, 120);

  MenuColor clickedBackgroundColor = MenuColor(255, 255, 255, 255);

  MenuMargin padding = MenuMargin();

  CVector2D pivot = CVector2D(-1.0f, -1.0f);

  HorizontalAlign textHorizontalAlign = HorizontalAlign::Middle;
  VerticalAlign textVerticalAlign = VerticalAlign::Middle;
};

class IContainer {
public:
  bool visible = true;

  std::string tag;
  std::string text;

  CVector2D localPosition = CVector2D(0, 0);
  CVector2D localSize = CVector2D(200, 200);
  CVector2D scale = CVector2D(1, 1);
  float opacity = 1.0f;

  IFont textFont;

  bool canBlockTouchEvents = false;
  bool canClickThrough = false;

  bool canDrag = false;

  bool showDimensions = false;

  IEventListener<> *onClick;
  IEventListener<> *onUpdateDimensions;

  IStyle style;
};

class IMenuSZK {
public:
  unsigned int time = 0;
  unsigned int deltaTime = 0;

  virtual IWindow *CreateWindow(float x, float y, float width,
                                std::string title) = 0;

  virtual void AddCellphoneScript(std::string text, std::string iconPath,
                                  std::function<void()> fn) = 0;

  IEventListener<GameEntity> *onPedFound = 0;
  IEventListener<GameEntity> *onPedDestroy = 0;

  virtual std::vector<GameEntity> GetPeds() = 0;
};
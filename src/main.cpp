#include <SDL3/SDL.h>
#include <joyconlib/joycon_manager.hpp>

#include <cstdlib>
// needs to include after cstdlib
#include <GamepadMotionHelpers/GamepadMotion.hpp>

#include <raylib.h>
#include <raymath.h>

#include <format>
#include <memory>
#include <numbers>
#include <print>

struct Joycon {
  JoyconManager joycon;
  GamepadMotion motion_l;
  GamepadMotion motion_r;

  auto scan() -> bool;
  auto update() -> bool;

  auto get_quaternion_l() -> std::tuple<float, float, float, float>;
  auto get_quaternion_r() -> std::tuple<float, float, float, float>;

  auto is_button_pressed(SDL_GamepadButton button) -> bool;
  auto is_zbutton_pressed(SDL_GamepadAxis axis) -> bool;
  auto get_axis(SDL_GamepadAxis axis) -> int16_t;

  auto print_joycon() -> void;
  auto print_motion() -> void;
  auto print() -> void;
};

auto Joycon::scan() -> bool {
  auto exists = this->joycon.scan();

  if (exists) {
    // left
    this->motion_l.SetCalibrationMode(
        GamepadMotionHelpers::CalibrationMode::Stillness |
        GamepadMotionHelpers::CalibrationMode::SensorFusion);
    // right
    this->motion_r.SetCalibrationMode(
        GamepadMotionHelpers::CalibrationMode::Stillness |
        GamepadMotionHelpers::CalibrationMode::SensorFusion);
  }

  return exists;
}

auto Joycon::update() -> bool {
  if (!this->joycon.connected()) {
    if (!joycon.scan()) {
      return false;
    }
  }

  auto updated = this->joycon.update();

  if (updated) {

    // For gyro, SDL reports numbers in radian.
    // So, we convert radian to degree.
    //
    // see:
    // https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_switch.c#L1080-L1083
    //
    float r2d = 180.0 / std::numbers::pi;

    // note for coordinates:
    //
    // GamepadMotion uses playstation controller coordinates (Y-up).
    //
    // SDL converts joycon coordinates into playstation controller
    // coordinates inside its implementation.
    // So, we do not need to take care of the difference.
    //
    // see:
    // https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_switch.c#L2291-L2294

    // left
    this->motion_l.ProcessMotion(this->joycon.gyro_l[0] * r2d, //
                                 this->joycon.gyro_l[1] * r2d, //
                                 this->joycon.gyro_l[2] * r2d, //
                                 this->joycon.accel_l[0],      //
                                 this->joycon.accel_l[1],      //
                                 this->joycon.accel_l[2],      //
                                 this->joycon.delta_time / 1000.0);
    // right
    this->motion_r.ProcessMotion(this->joycon.gyro_r[0] * r2d, //
                                 this->joycon.gyro_r[1] * r2d, //
                                 this->joycon.gyro_r[2] * r2d, //
                                 this->joycon.accel_r[0],      //
                                 this->joycon.accel_r[1],      //
                                 this->joycon.accel_r[2],      //
                                 this->joycon.delta_time / 1000.0);
  }

  return updated;
}

auto Joycon::get_quaternion_l() -> std::tuple<float, float, float, float> {
  float w, x, y, z;

  this->motion_l.GetOrientation(w, x, y, z);

  return std::tuple<float, float, float, float>{w, x, y, z};
}

auto Joycon::get_quaternion_r() -> std::tuple<float, float, float, float> {
  float w, x, y, z;

  this->motion_r.GetOrientation(w, x, y, z);

  return std::tuple<float, float, float, float>{w, x, y, z};
}

auto Joycon::is_button_pressed(SDL_GamepadButton button) -> bool {
  return this->joycon.is_button_pressed(button);
}

auto Joycon::is_zbutton_pressed(SDL_GamepadAxis axis) -> bool {
  return this->joycon.is_zbutton_pressed(axis);
}

auto Joycon::get_axis(SDL_GamepadAxis axis) -> int16_t {
  return this->joycon.get_axis(axis);
}

auto Joycon::print_joycon() -> void { this->joycon.print_data(); }

auto Joycon::print_motion() -> void {
  // left
  {
    auto [w, x, y, z] = this->get_quaternion_l();

    std::println("[L] w: {}, x: {}, y: {}, z: {}", w, x, y, z);
  }
  // right
  {
    auto [w, x, y, z] = this->get_quaternion_r();

    std::println("[R] w: {}, x: {}, y: {}, z: {}", w, x, y, z);
  }
}

auto Joycon::print() -> void {
  this->print_joycon();
  this->print_motion();
}

//------------------------------------------------------------------------------

auto draw_gamepad(Joycon &joycon) -> void {

  // Color
  auto white = Color{255, 255, 255, 255};
  auto black = Color{0, 0, 0, 255};

  auto font_size = 20;

  auto right_base = 680;
  auto middle_base = 600;

  auto bt_up = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_DPAD_UP);
  auto bt_down = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
  auto bt_left = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
  auto bt_right = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
  auto bt_a = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_EAST);
  auto bt_b = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_SOUTH);
  auto bt_x = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_NORTH);
  auto bt_y = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_WEST);
  auto bt_l = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
  auto bt_r = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
  auto bt_l_stick = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_LEFT_STICK);
  auto bt_r_stick = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_RIGHT_STICK);
  auto bt_plus = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_START);
  auto bt_minus = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_BACK);
  auto bt_home = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_GUIDE);
  auto bt_capture = joycon.is_button_pressed(SDL_GAMEPAD_BUTTON_MISC1);

  auto bt_zl = joycon.is_zbutton_pressed(SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
  auto bt_zr = joycon.is_zbutton_pressed(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);

  auto st_l_x = joycon.get_axis(SDL_GAMEPAD_AXIS_LEFTX);
  auto st_l_y = joycon.get_axis(SDL_GAMEPAD_AXIS_LEFTY);
  auto st_r_x = joycon.get_axis(SDL_GAMEPAD_AXIS_RIGHTX);
  auto st_r_y = joycon.get_axis(SDL_GAMEPAD_AXIS_RIGHTY);

  // left
  {
    // quaternion data
    auto [w, x, y, z] = joycon.get_quaternion_l();

    // display quaternion values
    {
      auto str = std::format("w: {}", w);
      auto text = str.c_str();
      auto left = 10;
      auto top = 10;

      DrawText(text, left, top, font_size, black);
    }
    {
      auto str = std::format("x: {}", x);
      auto text = str.c_str();
      auto left = 10;
      auto top = 40;

      DrawText(text, left, top, font_size, black);
    }
    {
      auto str = std::format("y: {}", y);
      auto text = str.c_str();
      auto left = 10;
      auto top = 70;

      DrawText(text, left, top, font_size, black);
    }
    {
      auto str = std::format("z: {}", z);
      auto text = str.c_str();
      auto left = 10;
      auto top = 100;

      DrawText(text, left, top, font_size, black);
    }
  }

  // right
  {
    // quaternion data
    auto [w, x, y, z] = joycon.get_quaternion_r();

    // display quaternion values
    {
      auto str = std::format("w: {}", w);
      auto text = str.c_str();
      auto left = right_base + 10;
      auto top = 10;

      DrawText(text, left, top, font_size, black);
    }
    {
      auto str = std::format("x: {}", x);
      auto text = str.c_str();
      auto left = right_base + 10;
      auto top = 40;

      DrawText(text, left, top, font_size, black);
    }
    {
      auto str = std::format("y: {}", y);
      auto text = str.c_str();
      auto left = right_base + 10;
      auto top = 70;

      DrawText(text, left, top, font_size, black);
    }
    {
      auto str = std::format("z: {}", z);
      auto text = str.c_str();
      auto left = right_base + 10;
      auto top = 100;

      DrawText(text, left, top, font_size, black);
    }
  }

  {
    auto str = std::format("[-]: {}", bt_minus);
    auto text = str.c_str();
    auto left = 10;
    auto top = middle_base - 320;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Capt.: {}", bt_capture);
    auto text = str.c_str();
    auto left = 170;
    auto top = middle_base - 320;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("L: {}", bt_l);
    auto text = str.c_str();
    auto left = 10;
    auto top = middle_base - 280;
    auto width = 300;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("ZL: {}", bt_zl);
    auto text = str.c_str();
    auto left = 10;
    auto top = middle_base - 240;
    auto width = 300;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Up: {}", bt_up);
    auto text = str.c_str();
    auto left = 80;
    auto top = middle_base - 200;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Left: {}", bt_left);
    auto text = str.c_str();
    auto left = 10;
    auto top = middle_base - 160;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Right: {}", bt_right);
    auto text = str.c_str();
    auto left = 170;
    auto top = middle_base - 160;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Down: {}", bt_down);
    auto text = str.c_str();
    auto left = 80;
    auto top = middle_base - 120;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("LS: {}", bt_l_stick);
    auto text = str.c_str();
    auto left = 10;
    auto top = middle_base - 80;
    auto width = 140;
    auto height = 70;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 25;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("LS X: {}", st_l_x);
    auto text = str.c_str();
    auto left = 170;
    auto top = middle_base - 80;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 5;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("LS Y: {}", st_l_y);
    auto text = str.c_str();
    auto left = 170;
    auto top = middle_base - 40;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 5;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Home: {}", bt_home);
    auto text = str.c_str();
    auto left = right_base + 10;
    auto top = middle_base - 320;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("[+]: {}", bt_plus);
    auto text = str.c_str();
    auto left = right_base + 170;
    auto top = middle_base - 320;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("R: {}", bt_r);
    auto text = str.c_str();
    auto left = right_base + 10;
    auto top = middle_base - 280;
    auto width = 300;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("ZR: {}", bt_zr);
    auto text = str.c_str();
    auto left = right_base + 10;
    auto top = middle_base - 240;
    auto width = 300;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("X: {}", bt_x);
    auto text = str.c_str();
    auto left = right_base + 80;
    auto top = middle_base - 200;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("Y: {}", bt_y);
    auto text = str.c_str();
    auto left = right_base + 10;
    auto top = middle_base - 160;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("A: {}", bt_a);
    auto text = str.c_str();
    auto left = right_base + 170;
    auto top = middle_base - 160;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("B: {}", bt_b);
    auto text = str.c_str();
    auto left = right_base + 80;
    auto top = middle_base - 120;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("RS: {}", bt_r_stick);
    auto text = str.c_str();
    auto left = right_base + 10;
    auto top = middle_base - 80;
    auto width = 140;
    auto height = 70;
    auto color = black;
    auto tx_left = left + 10;
    auto tx_top = top + 25;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("RS X: {}", st_r_x);
    auto text = str.c_str();
    auto left = right_base + 170;
    auto top = middle_base - 80;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 5;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }

  {
    auto str = std::format("RS Y: {}", st_r_y);
    auto text = str.c_str();
    auto left = right_base + 170;
    auto top = middle_base - 40;
    auto width = 140;
    auto height = 30;
    auto color = black;
    auto tx_left = left + 5;
    auto tx_top = top + 5;

    DrawRectangleLines(left, top, width, height, color);
    DrawText(text, tx_left, tx_top, font_size, color);
  }
}

auto update_screen(Joycon &joycon, Model &model) -> void {

  // Color
  auto white = Color{255, 255, 255, 255};
  auto black = Color{0, 0, 0, 255};

  ClearBackground(white);

  // Camera
  auto camera = Camera();
  // look from behind
  camera.position = Vector3{0.0, 50.0, -120.0};
  camera.target = Vector3{0.0, 10.0, 0.0};
  camera.up = Vector3{0.0, 1.0, 0.0};
  camera.fovy = 30.0;
  camera.projection = CAMERA_PERSPECTIVE;

  BeginDrawing();

  BeginMode3D(camera);

  // left
  {
    // Model transformation
    auto [w, x, y, z] = joycon.get_quaternion_l();

    // axis and angle
    Vector3 axis;
    float angle;
    auto q = Quaternion{x, y, z, w};
    QuaternionToAxisAngle(q, &axis, &angle);

    // radian to degree
    float r2d = 180.0 / std::numbers::pi;
    auto deg_axis = Vector3{axis.x * r2d, axis.y * r2d, axis.z * r2d};
    auto deg_angle = angle * r2d;

    Vector3 position = {10.0, 0.0, 0.0};
    Vector3 scale = {1.0, 1.0, 1.0};

    DrawModelWiresEx(model, position, deg_axis, deg_angle, scale, black);
  }

  // right
  {
    // Model transformation
    auto [w, x, y, z] = joycon.get_quaternion_r();

    // axis and angle
    Vector3 axis;
    float angle;
    auto q = Quaternion{x, y, z, w};
    QuaternionToAxisAngle(q, &axis, &angle);

    // radian to degree
    float r2d = 180.0 / std::numbers::pi;
    auto deg_axis = Vector3{axis.x * r2d, axis.y * r2d, axis.z * r2d};
    auto deg_angle = angle * r2d;

    Vector3 position = {-10.0, 0.0, 0.0};
    Vector3 scale = {1.0, 1.0, 1.0};

    DrawModelWiresEx(model, position, deg_axis, deg_angle, scale, black);
  }

  EndMode3D();

  draw_gamepad(joycon);

  EndDrawing();
}

auto update(Joycon &joycon, Model &model) -> void {
  joycon.update();
  update_screen(joycon, model);
}

auto loop(Joycon &joycon) -> void {
  // create a 3D model
  auto mesh = GenMeshCone(8.0, 16.0, 8.0);
  auto model = LoadModelFromMesh(mesh);

  while (!WindowShouldClose()) {
    update(joycon, model);
  }

  // clean up
  UnloadModel(model);
}

auto init_sdl() -> void {
  if (!SDL_Init(SDL_INIT_GAMEPAD)) {
    exit(1);
  }
}

auto init_joycon() -> Joycon {
  auto joycon = Joycon();

  if (!joycon.scan()) {
    exit(1);
  }

  return joycon;
}

auto create_window() -> void {
  int width = 1000;
  int height = 600;
  auto title = "My Joycon Window";
  InitWindow(width, height, title);
}

auto main() -> int {
  init_sdl();

  auto joycon = init_joycon();

  create_window();

  loop(joycon);

  CloseWindow();
}

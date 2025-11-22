# 💡 RTC-Controlled Automatic Light Switch Actuator

An Arduino project that uses a Real-Time Clock (RTC) module (DS3231) and a Servo Motor to automatically flip a light switch at a set time. This simple mechanism can be used to simulate a sunrise alarm or automate daily routines.

## 🌟 Features

- **Time-Based Automation:** Uses the high-precision DS3231 RTC module to ensure the switch is flipped at the exact scheduled time, regardless of the Arduino's power state.
- **Servo Actuation:** A servo motor is used to physically move the switch lever to the "ON" position and then return to the "OFF" position.
- **Single-Minute Action:** The `actionDone` flag prevents the servo from continuously moving for the entire minute when the alarm time is reached.

## 🛠️ Components Required

| Component         | Quantity | Description                              |
| :---------------- | :------: | :--------------------------------------- |
| **Arduino** Board |    1     | e.g., Arduino Uno, Nano                  |
| **RTC Module**    |    1     | DS3231 (Recommended for precision)       |
| **Servo Motor**   |    1     | Standard micro servo (SG90) or similar   |
| **Jumper Wires**  |    -     | For connections                          |
| **Power Supply**  |    -     | 5V supply for the Arduino and components |

## 🔌 Wiring Diagram (Fritzing/Sketch recommended)

The specific wiring might vary slightly based on your switch mechanism, but the primary connections are as follows:

| Component Pin                 | Connects to Arduino Pin       |
| :---------------------------- | :---------------------------- |
| **RTC DS3231** (SCL)          | Analog Pin A5 (SCL)           |
| **RTC DS3231** (SDA)          | Analog Pin A4 (SDA)           |
| **RTC DS3231** (VCC)          | 5V                            |
| **RTC DS3231** (GND)          | GND                           |
| **Servo Motor** (Signal/Data) | Digital Pin **9**             |
| **Servo Motor** (VCC)         | 5V (or external power source) |
| **Servo Motor** (GND)         | GND                           |

## 📚 Libraries

This project requires three standard Arduino libraries:

1.  **`Wire.h`:** For I2C communication with the RTC module. (Usually pre-installed)
2.  **`RTClib.h`:** Adafruit's RTC library.
    - _You can install this via the Arduino IDE Library Manager by searching for **"RTClib"**._
3.  **`Servo.h`:** For controlling the servo motor. (Usually pre-installed)

## ⚙️ Configuration and Code Setup

1.  **Install Libraries:** Ensure the required libraries (especially `RTClib`) are installed in your Arduino IDE.
2.  **Set Time:**
    - In the `setup()` function of the code, uncomment the following line **once** to set the RTC to the current time when you upload the sketch:
      ```cpp
      // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      ```
    - After the first upload, **re-comment** this line and upload again. If you leave it uncommented, the time will be reset to the compile time every time the Arduino is powered on.
3.  **Adjust Alarm Time:** Modify the `ALARM_HOUR` and `ALARM_MINUTE` constants to your desired switch-flipping time (24-hour format).

    ```cpp
    const int ALARM_HOUR = 5; // e.g., 5 AM
    const int ALARM_MINUTE = 30; // e.g., 30 minutes
    ```

4.  **Calibrate Servo Angles:** Adjust `ANGLE_OFF` and `ANGLE_ON` to match the exact angles needed to safely flip your physical light switch mechanism.

    ```cpp
    const int ANGLE_OFF = 0;  // Angle when the switch is OFF
    const int ANGLE_ON = 60;  // Angle to momentarily flip the switch ON
    ```

## 🚀 How It Works (Code Logic)

1.  The `setup()` function initializes the Serial Monitor, attaches the servo to pin 9, and checks for the RTC module. It then moves the servo to the initial `ANGLE_OFF` position.
2.  The `loop()` function continuously reads the current time (`now`) from the RTC module.
3.  **Alarm Check:** The main `if` condition checks three things:
    - `now.hour() == ALARM_HOUR`
    - `now.minute() == ALARM_MINUTE`
    - `!actionDone` (Has the action been performed in this specific minute?)
4.  If all conditions are true, the servo runs a small loop to sweep from `ANGLE_OFF` (0) to `ANGLE_ON` (60) and then back, simulating a press/flip action. The `actionDone` flag is set to `true`.
5.  **Reset:** The final `if` condition resets `actionDone = false` as soon as the minute passes the `ALARM_MINUTE`, preparing the system for the next day's alarm.

---

Made by Myophily, Assisted by Gemini 2.5 pro, 2024

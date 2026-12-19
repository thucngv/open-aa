# OpenAA

**English** | [Tiếng Việt](README.vi.md) | [中文](README.zh.md)

**OpenAA** is an alternative to the phone side of Android Auto. Install it on your Android phone, connect it to a car or head unit that supports Android Auto (USB or wireless), and use your regular phone apps on the car screen. No Google Play Services required.

> **Disclaimer:** OpenAA is an independent project. It is not affiliated with, endorsed by, or a product of Google. Android Auto is a trademark of Google LLC.

## Features

- 🔌 **Wired and wireless**: connect over USB, or wirelessly via Bluetooth + Wi-Fi.
- 📱 **Phone apps on the car screen**: run normal Android apps on the car display and control them by touch.
- 🔊 **Car audio**: music, navigation and calls play through the car speakers.
- 🎙️ **Voice assistant**: open apps, play music or find YouTube videos by voice (English, Vietnamese & Mandarin Chinese).
- 🔓 **No root, no Shizuku**: built-in ADB system access. Pair once with Wireless debugging and OpenAA tries to reconnect by itself (depends on the phone).
- 🚫 **No Google Play Services**: works on phones without Google services.
- 🌍 **25+ languages**.

## Screenshots

Captured with the Android Auto Desktop Head Unit.

### Dashboard

![OpenAA dashboard with navigation shortcuts and media controls](screenshots/dashboard.png)

### YouTube

![YouTube running on the head unit](screenshots/youtube.png)

### App launcher

![OpenAA app launcher](screenshots/app-launcher.png)

### Split screen

![YouTube and Chrome displayed side by side](screenshots/split-screen.png)

## Requirements

- A car or head unit with **Android Auto** support (built-in, or a compatible adapter).
- An Android phone running **Android 11 or newer** (ARM64).
  - On **Android 12 and older**, phone apps show on the car screen only while the phone screen is on and unlocked.
- **Developer options** turned on, to pair OpenAA once with **Wireless debugging** (Wi-Fi needed while pairing). This is needed to show phone apps on the car screen.
- For wireless: Bluetooth and Wi-Fi on both the phone and the car.

## Installation

1. Download the latest `.apk` from [Releases](../../releases).
2. Open the file on your phone and allow installing from unknown sources if asked.
3. Open OpenAA and follow the setup screens to grant the required permissions.

## Usage

### System access (one-time setup)

OpenAA uses a built-in ADB connection to show phone apps on the car screen. No root, Shizuku or computer needed.

1. Turn on **Developer options** (**About phone** → tap **Build number** 7 times).
2. Connect to Wi-Fi. In OpenAA, open **System access** → **Open Wireless debugging** and turn it on.
3. Tap **Pair device with pairing code** and enter the six-digit code in **OpenAA's notification** (allow notifications if asked).

**Wi-Fi:** needed only for the first pairing. Any network works, even without Internet. No Wi-Fi nearby? Connect to a hotspot from a second phone (no mobile data needed).

**Afterwards:** OpenAA tries to turn Wireless debugging back on and reconnect by itself, even after a restart. **This depends on the phone:** it usually works on Wi-Fi (including the car's Wi-Fi in wireless mode), while without Wi-Fi it works only on some ROMs. If it doesn't reconnect, connect to Wi-Fi and turn on Wireless debugging manually.

**Or start from a computer:** turn on USB debugging, connect to a computer and run the command OpenAA shows. Repeat after every phone restart.

### USB connection

1. Plug your phone into the car's Android Auto USB port with a data cable.
2. When Android asks which app to open, choose **OpenAA**.
3. If another app opens instead, clear its "Open by default" setting in Android Settings and plug in again.

### Wireless connection

1. Turn on Bluetooth and Wi-Fi, and pair your phone with the car in Bluetooth settings.
2. Allow the Nearby devices / Location permissions (Android 17 also needs **Local network**).
3. In OpenAA, open the wireless page, select your car, and accept the request to join the car's Wi-Fi.

### Phone apps on the car screen

1. Set up **System access** (see above).
2. In OpenAA, choose which apps appear on the car screen.
3. When connected, tap an app in the car's app grid to open it.

### Voice assistant

Tap the microphone on the car screen and say a command, for example:

- "Open Google Maps"
- "Play music by Taylor Swift"
- "Play a pho recipe video on YouTube"

Video search needs an internet connection.

## Tips

- On some phones (Xiaomi, Oppo, Vivo, Huawei…), allow **autostart** and turn off **battery optimization** for OpenAA so the connection stays alive in the background.
- If the car screen stays black, unplug the cable, close OpenAA and try again.
- Car audio for some apps may require system access or screen-sharing permission.
- On some phones, plugging into the car over USB briefly drops system access. If it was paired with Wireless debugging, OpenAA tries to reconnect by itself. If it keeps dropping, open **Developer options → Default USB configuration** and choose **No data transfer** (charging only).

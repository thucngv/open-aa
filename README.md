# OpenAA

**English** | [Tiếng Việt](README.vi.md) | [中文](README.zh.md)

**OpenAA** is an alternative to the phone side of Android Auto. Install it on your Android phone, connect it to a car or head unit that supports Android Auto (USB or wireless), and use your regular phone apps on the car screen. No Google Play Services required.

> **Disclaimer:** OpenAA is an independent project. It is not affiliated with, endorsed by, or a product of Google. Android Auto is a trademark of Google LLC.

## Features

- 🔌 **Wired and wireless**: connect over USB, or wirelessly via Bluetooth + Wi-Fi.
- 📱 **Phone apps on the car screen**: run normal Android apps on the car display and control them by touch.
- 🔊 **Car audio**: music, navigation and calls play through the car speakers.
- 🎙️ **Voice assistant**: open apps, play music or find YouTube videos by voice (English, Vietnamese & Mandarin Chinese).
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
- [Shizuku](https://shizuku.rikka.app/) installed and running, to show phone apps on the car screen.
- For wireless: Bluetooth and Wi-Fi on both the phone and the car.

## Installation

1. Download the latest `.apk` from [Releases](../../releases).
2. Open the file on your phone and allow installing from unknown sources if asked.
3. Open OpenAA and follow the setup screens to grant the required permissions.

## Usage

### USB connection

1. Plug your phone into the car's Android Auto USB port with a data cable.
2. When Android asks which app to open, choose **OpenAA**.
3. If another app opens instead, clear its "Open by default" setting in Android Settings and plug in again.

### Wireless connection

1. Turn on Bluetooth and Wi-Fi, and pair your phone with the car in Bluetooth settings.
2. Allow the Nearby devices / Location permissions (Android 17 also needs **Local network**).
3. In OpenAA, open the wireless page, select your car, and accept the request to join the car's Wi-Fi.

### Phone apps on the car screen

1. Install and start [Shizuku](https://shizuku.rikka.app/), then grant OpenAA access in Shizuku.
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
- Car audio for some apps may require Shizuku or screen-sharing permission.
- If Shizuku stops when you plug the phone into the car over USB, open **Developer options → Default USB configuration** and choose **No data transfer** (charging only), then start Shizuku again.

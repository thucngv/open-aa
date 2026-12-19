# OpenAA

[English](README.md) | **Tiếng Việt** | [中文](README.zh.md)

**OpenAA** là ứng dụng thay thế phần chạy trên điện thoại của Android Auto. Chỉ cần cài lên điện thoại Android, kết nối với xe hoặc màn hình có hỗ trợ Android Auto (qua cáp USB hoặc không dây) là có thể dùng các ứng dụng quen thuộc trên điện thoại ngay trên màn hình xe. Không cần Google Play Services.

> **Lưu ý:** OpenAA là dự án độc lập, không liên kết, không được bảo trợ và không phải sản phẩm của Google. Android Auto là nhãn hiệu của Google LLC.
>
> Tương tự, OpenAA không liên kết, không được bảo trợ, không phải sản phẩm của GOFA và không nhằm mục đích quảng cáo cho GOFA. GOFA là nhãn hiệu của chủ sở hữu tương ứng; OpenAA chỉ hỗ trợ đọc dữ liệu HUD để hiển thị trên màn hình xe.

## Tính năng

- 🔌 **Có dây và không dây**: kết nối qua cáp USB, hoặc không dây qua Bluetooth + Wi-Fi.
- 📱 **Ứng dụng điện thoại trên màn hình xe**: chạy các ứng dụng Android thông thường trên màn hình xe và điều khiển bằng cảm ứng.
- 🔊 **Âm thanh qua loa xe**: nhạc, chỉ đường và cuộc gọi phát qua loa xe.
- 🎙️ **Trợ lý giọng nói**: mở ứng dụng, phát nhạc hoặc tìm video YouTube bằng giọng nói (tiếng Anh, tiếng Việt và tiếng Trung phổ thông).
- 🛣️ **Bong bóng GOFA**: hiện tốc độ, tốc độ giới hạn, biển báo và camera giao thông từ GOFA (qua HUD ESP32) ngay trên màn hình xe.
- 🔓 **Không cần root, không cần Shizuku**: quyền hệ thống qua ADB tích hợp sẵn. Chỉ ghép đôi một lần bằng Gỡ lỗi không dây, sau đó OpenAA thử tự kết nối lại (tuỳ điện thoại).
- 🚫 **Không cần Google Play Services**: chạy được trên điện thoại không có dịch vụ Google.
- 🌍 **Hơn 25 ngôn ngữ**.

## Ảnh chụp màn hình

Chụp bằng Android Auto Desktop Head Unit.

### Màn hình chính

![Màn hình chính OpenAA với lối tắt chỉ đường và điều khiển nhạc](screenshots/dashboard.png)

### YouTube

![YouTube chạy trên màn hình xe](screenshots/youtube.png)

### Danh sách ứng dụng

![Danh sách ứng dụng của OpenAA](screenshots/app-launcher.png)

### Chia đôi màn hình

![YouTube và Chrome hiển thị cạnh nhau](screenshots/split-screen.png)

## Yêu cầu

- Xe hoặc màn hình có hỗ trợ **Android Auto** (tích hợp sẵn hoặc qua bộ chuyển đổi tương thích).
- Điện thoại Android chạy **Android 11 trở lên** (ARM64).
  - Trên **Android 12 trở xuống**, ứng dụng điện thoại chỉ hiển thị trên màn hình xe khi màn hình điện thoại vẫn sáng và không bị khóa.
- Đã bật **Tuỳ chọn nhà phát triển** để ghép đôi OpenAA một lần qua **Gỡ lỗi không dây** (cần Wi-Fi khi ghép đôi). Đây là điều kiện để hiển thị ứng dụng điện thoại trên màn hình xe.
- Với kết nối không dây: cả điện thoại và xe đều cần Bluetooth và Wi-Fi.

## Cài đặt

1. Tải file `.apk` mới nhất tại [Releases](../../releases).
2. Mở file trên điện thoại, cho phép cài ứng dụng từ nguồn không xác định nếu được hỏi.
3. Mở OpenAA và làm theo các bước hướng dẫn để cấp quyền cần thiết.

## Cách sử dụng

### Quyền hệ thống (thiết lập một lần)

OpenAA dùng kết nối ADB tích hợp sẵn để hiện ứng dụng điện thoại trên màn hình xe. Không cần root, Shizuku hay máy tính.

1. Bật **Tuỳ chọn nhà phát triển** (**Giới thiệu về điện thoại** → chạm **Số hiệu bản tạo** 7 lần).
2. Kết nối Wi-Fi. Trong OpenAA, mở **Quyền hệ thống** → **Mở Gỡ lỗi không dây** và bật lên.
3. Nhấn **Ghép nối thiết bị bằng mã ghép nối** và nhập mã 6 số vào **thông báo của OpenAA** (cho phép thông báo nếu được hỏi).

**Wi-Fi:** chỉ bắt buộc ở lần ghép đôi đầu tiên. Mạng nào cũng được, không cần Internet. Không có Wi-Fi thì kết nối tạm vào điểm phát của một điện thoại khác (không cần dữ liệu di động).

**Các lần sau:** OpenAA thử tự bật lại Gỡ lỗi không dây và tự kết nối, kể cả sau khi khởi động lại máy. **Việc này tuỳ điện thoại:** khi có Wi-Fi (kể cả Wi-Fi của xe khi kết nối không dây) thường chạy được; khi không có Wi-Fi chỉ một số ROM chạy được. Nếu không tự kết nối lại, hãy kết nối Wi-Fi và bật Gỡ lỗi không dây thủ công.

**Hoặc khởi động bằng máy tính:** bật Gỡ lỗi USB, cắm vào máy tính và chạy lệnh OpenAA hiển thị. Phải chạy lại sau mỗi lần khởi động lại điện thoại.

### Kết nối USB

1. Cắm điện thoại vào cổng USB Android Auto của xe bằng cáp có truyền dữ liệu.
2. Khi Android hỏi mở bằng ứng dụng nào, chọn **OpenAA**.
3. Nếu ứng dụng khác tự mở, hãy xoá mục "Mở theo mặc định" của ứng dụng đó trong Cài đặt Android rồi cắm lại.

### Kết nối không dây

1. Bật Bluetooth và Wi-Fi, ghép đôi điện thoại với xe trong cài đặt Bluetooth.
2. Cho phép quyền Thiết bị lân cận / Vị trí (Android 17 cần thêm quyền **Mạng cục bộ**).
3. Trong OpenAA, mở trang kết nối không dây, chọn xe và chấp nhận yêu cầu kết nối Wi-Fi của xe.

### Ứng dụng điện thoại trên màn hình xe

1. Thiết lập **Quyền hệ thống** (xem ở trên).
2. Trong OpenAA, chọn các ứng dụng sẽ hiện trên màn hình xe.
3. Khi đã kết nối, chạm vào ứng dụng trong danh sách trên màn hình xe để mở.

### Trợ lý giọng nói

Chạm vào biểu tượng micro trên màn hình xe và nói lệnh, ví dụ:

- "Mở Google Maps"
- "Phát nhạc của Sơn Tùng"
- "Mở video hướng dẫn nấu phở bò trên YouTube"

Tìm video cần có kết nối Internet.

### Bong bóng tốc độ GOFA

OpenAA có thể hiện bong bóng tốc độ trên màn hình xe với dữ liệu từ ứng dụng GOFA: tốc độ hiện tại, tốc độ giới hạn, biển báo và camera giao thông. Cần một **ESP32** nạp firmware [`GofaHUD`](GofaHUD) làm HUD và giao diện OpenAA ở **tiếng Việt**.

Tóm tắt: nạp firmware cho ESP32, kết nối GOFA với `GOFA-HUD`, rồi trong OpenAA vào **Bong bóng tốc độ** → chọn nguồn **GOFA HUD** → **Chọn HUD**.

Hướng dẫn chi tiết: [GOFA-HUD.vi.md](GOFA-HUD.vi.md) · Tài liệu GOFA: [GOFA HUD Platform](https://hud.platform.gofa.vn/docs).

## Mẹo

- Trên một số điện thoại (Xiaomi, Oppo, Vivo, Huawei…), hãy cho phép **tự khởi động** và tắt **tối ưu hoá pin** cho OpenAA để giữ kết nối khi chạy nền.
- Nếu màn hình xe vẫn đen, hãy rút cáp, đóng OpenAA rồi thử lại.
- Âm thanh của một số ứng dụng có thể cần quyền hệ thống hoặc quyền chia sẻ màn hình.
- Trên một số máy, khi cắm USB vào xe, quyền hệ thống có thể bị ngắt trong giây lát. Nếu đã ghép đôi bằng Gỡ lỗi không dây, OpenAA sẽ thử tự kết nối lại. Nếu vẫn bị ngắt liên tục, hãy vào **Tuỳ chọn nhà phát triển → Cấu hình USB mặc định** và chọn **Không truyền dữ liệu** (chỉ sạc).

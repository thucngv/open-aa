# Tích hợp bong bóng tốc độ GOFA

[← Quay lại README](README.vi.md)

> **Lưu ý:** OpenAA là dự án độc lập, không liên kết, không được bảo trợ, không phải sản phẩm của GOFA và không nhằm mục đích quảng cáo cho GOFA. GOFA là nhãn hiệu của chủ sở hữu tương ứng; OpenAA chỉ hỗ trợ đọc dữ liệu HUD để hiển thị trên màn hình xe.

OpenAA có thể hiện một bong bóng nhỏ trên màn hình xe với dữ liệu từ ứng dụng GOFA: tốc độ hiện tại, tốc độ giới hạn, biển báo (cấm vượt, cấm rẽ, khu dân cư, trạm thu phí…) và cảnh báo camera kèm khoảng cách. Tốc độ vượt giới hạn được tô đỏ.

Dữ liệu đi qua một **ESP32 đóng vai HUD GOFA**: ứng dụng GOFA gửi dữ liệu HUD tới ESP32, còn OpenAA nhận bản sao qua một kênh BLE riêng (GOFA mirror). Ứng dụng GOFA vẫn giữ kết nối riêng với HUD.

## Yêu cầu

- Bo mạch **ESP32 DevKit** (ESP32 Dev Module / WROOM-32) nạp firmware trong thư mục [`GofaHUD`](GofaHUD). Chỉ cần ESP32 và cáp USB cấp nguồn, không cần màn hình.
- Ứng dụng GOFA trên điện thoại, đã đăng ký và kết nối với HUD theo [tài liệu tích hợp GOFA HUD Platform](https://hud.platform.gofa.vn/docs).
- OpenAA dùng giao diện **tiếng Việt** (nguồn GOFA HUD chỉ có ở ngôn ngữ này).

## Nạp firmware cho ESP32

1. Mở `GofaHUD/GofaHud.ino` trong Arduino IDE.
2. Trong Board Manager, cài **esp32 by Espressif Systems**. Trong Library Manager, cài **NimBLE-Arduino** của h2zero (bản 2.x).
3. Chọn board **ESP32 Dev Module**, chọn cổng USB và bấm **Upload**. ESP32 sẽ quảng bá Bluetooth với tên **GOFA-HUD**.

## Kết nối với OpenAA

1. Bật Bluetooth, đăng ký địa chỉ MAC Bluetooth của ESP32 theo [tài liệu GOFA HUD Platform](https://hud.platform.gofa.vn/docs), rồi mở ứng dụng GOFA và kết nối với **GOFA-HUD** như một HUD bình thường.
2. Trong OpenAA, vào mục **Bong bóng tốc độ** và chọn nguồn **GOFA HUD**.
3. Bấm **Chọn HUD**, cấp quyền Bluetooth nếu được hỏi (Android 11 cần bật thêm Vị trí). Ứng dụng quét trong 12 giây; chọn **GOFA-HUD**.
4. Mở GOFA để có dữ liệu mới. Khi trạng thái hiện **Đang nhận dữ liệu**, bong bóng xuất hiện trên màn hình xe. Kéo bong bóng để đổi vị trí; chỉnh kích thước (80–125%) trong cài đặt.

Nếu bong bóng chưa có dữ liệu, hãy dùng nút **Khởi động lại GOFA** trong OpenAA (hoặc Buộc dừng rồi mở lại GOFA). Nếu HUD không phản hồi, kiểm tra nguồn ESP32 và khoảng cách tới điện thoại; OpenAA tự thử kết nối lại sau 5 giây.

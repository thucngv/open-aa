# GOFA HUD: firmware ESP32

Firmware cho **ESP32 DevKit** đóng vai HUD GOFA qua BLE, không cần màn hình. Ứng dụng GOFA gửi dữ liệu HUD tới ESP32; ESP32 chuyển tiếp bản sao qua service **GOFA mirror** để OpenAA hiển thị bong bóng tốc độ trên màn hình xe.

Tài liệu tích hợp GOFA: [GOFA HUD Platform](https://hud.platform.gofa.vn/docs).

## 1. Mở và nạp firmware

1. Giải nén ZIP, giữ nguyên thư mục `GofaHUD` rồi mở `GofaHUD/GofaHud.ino` trong **Arduino IDE**. Không copy từng đoạn mã riêng lẻ.
2. **Board Manager:** cài `esp32 by Espressif Systems`.
3. **Library Manager:** cài **NimBLE-Arduino** của h2zero (API 2.x, không dùng API callback 1.x) cùng các dependency được đề nghị.
4. Chọn board **ESP32 Dev Module** (cho ESP32 DevKit/WROOM-32 classic), chọn đúng cổng USB và bấm **Upload**.
5. Serial Monitor: **115200 baud**.

## 2. Phần cứng

Chỉ cần ESP32 và cáp USB để cấp nguồn, nạp firmware và đọc Serial. Không cần màn hình, SPI hoặc thư viện Adafruit.

## 3. BLE peripheral/server

Tên quảng bá: **`GOFA-HUD`**. Điện thoại chạy GOFA là central/client.

**Device Information service `0x180A`** (các characteristic READ):

| Characteristic | Giá trị |
| --- | --- |
| `0x2A24` | `EX1` (chuỗi) |
| `0x2A26` | `G1.1.2` (chuỗi) |
| `0x2A27` | `EX-REV1` (chuỗi) |
| `0x2A3F` | `0` (một byte nhị phân `00`) |

**GOFA service `0x2A60`**: cả sáu characteristic hỗ trợ WRITE và WRITE_NR:

| Characteristic | Nội dung |
| --- | --- |
| `0x3030` | Biển báo giao thông |
| `0x3031` | Tốc độ |
| `0x3032` | Âm thanh |
| `0x3033` | Quá tốc độ |
| `0x3038` | Dẫn đường (log thô, chưa giải mã schema) |
| `0x3039` | Đồng bộ giờ (log thô, chưa giải mã schema) |

- Profile này không cần subscribe NOTIFY.
- NimBLE tự xử lý phản hồi ATT cho WRITE có phản hồi. MTU ưu tiên 517; MTU thực tế do hai phía thương lượng và được log khi thay đổi.
- Có thêm **service mirror** riêng để OpenAA nhận dữ liệu biển báo và tốc độ qua NOTIFY:

| Thành phần | UUID |
| --- | --- |
| Service mirror | `b7a10001-6b4d-4c8f-9a21-8f026e4d9100` |
| Characteristic NOTIFY | `b7a10002-6b4d-4c8f-9a21-8f026e4d9100` |

- Callback dùng `NimBLEConnInfo&`, `getAddress()`, `getMTU()`.
- Tiếp tục quảng bá sau khi kết nối để GOFA vẫn quét thấy HUD nếu OpenAA kết nối trước; tự quảng bá lại sau khi mất kết nối.

### Nhận dạng quảng bá chưa hoàn chỉnh

Tài liệu GOFA chưa cung cấp prefix UUID (`XXXXXXXX-XXXX-XXXX-XXXX`), nên firmware không tự đặt prefix chính thức. Bản thử giữ tên `GOFA-HUD`, quảng bá service `0x2A60` và bật scan response. Cách này đã hoạt động trong môi trường thử, nhưng không đảm bảo mọi phiên bản GOFA đều nhận được thiết bị.

## 4. Protobuf và các giả định

| Kênh | Mapping |
| --- | --- |
| `0x3030` | field 1 = position1, 2 = position2, 3 = distance2, 4 = position3, 5 = distance3 |
| `0x3031` | **Tạm map:** field 1 = speed, giả định đơn vị km/h |
| `0x3032` | **Tạm map:** field 1 = soundId. Chỉ lưu/log, không phát âm thanh |
| `0x3033` | **Tạm map:** field 1 = overspeed (khác 0 là true), field 2 = soundType |

Cần đối chiếu packet thật để xác nhận speed/sound/overspeed. Khoảng cách được lưu nguyên giá trị; cần xác nhận đơn vị từ tài liệu hoặc packet. Không suy diễn ID chưa biết thành camera.

- Mỗi packet hợp lệ là một protobuf message đầy đủ cho chính characteristic đó: scalar vắng mặt = 0; packet rỗng là message mặc định 0. Đây không phải giao thức cập nhật delta. Cờ `hasDistance` phân biệt khoảng cách vắng mặt với giá trị 0.
- Varint uint64 được đọc an toàn; các trường HUD giới hạn uint32.
- Unknown field wire type 0/1/2/5 được bỏ qua nhưng vẫn log.
- Legacy group (wire 3/4), tag 0, packet bị cắt, tràn số hoặc sai wire type cho field đã biết: từ chối toàn bộ packet, giữ nguyên trạng thái.
- Không tự giải mã zigzag/signed/scaled number khi chưa có schema.

### ID biển báo

| ID | Ý nghĩa |
| --- | --- |
| 0 | Không có |
| 3–10 | 30, 40, 50, 60, 70, 80, 90, 100 km/h |
| 11 | 120 km/h |
| 12 / 13 | Vào / ra khỏi khu dân cư |
| 14 / 15 | Cấm vượt / hết cấm vượt |
| 17 / 18 | Trạm dừng nghỉ / trạm thu phí |
| 21 / 22 | Cấm rẽ trái / phải |
| 23 / 24 | Cấm rẽ trái / phải và quay đầu |
| 25 / 26 | Cấm quay đầu sang trái / phải |
| 27 | Cấm đi thẳng |
| 32 / 33 / 34 / 36 | Camera giao thông / camera phạt / camera đèn đỏ / camera AI |

ID khác được giữ nguyên, tên tra cứu là `Unknown`. Không có mapping 110 km/h. Giới hạn tốc độ chỉ lấy từ position1 có ID 3–11; ID khác xóa giới hạn.

## 5. Luồng chạy và log Serial

- Callback BLE kiểm tra bốn kênh `0x3030`–`0x3033` bằng bộ giải mã protobuf. Kết quả chỉ dùng để ghi log Serial; firmware không có màn hình nên không lưu trạng thái HUD.
- Hai kênh `0x3038`/`0x3039` chỉ ghi nhận dữ liệu thô, chưa suy đoán schema.
- Log được đưa vào queue 12 phần tử để `loop()` in UUID, độ dài, HEX và các field protobuf. Mỗi log chỉ giữ **64 byte đầu** để việc in Serial không làm chậm mirror; gói dài hơn được đánh dấu `...` và không giải mã. Khi queue đầy chỉ bỏ log, Serial báo số log bị bỏ.
- Mirror chỉ chuyển tiếp hai kênh OpenAA dùng: `0x3030` (biển báo) và `0x3031` (tốc độ). Mỗi kênh chỉ giữ **gói mới nhất** chưa gửi; gói cũ hơn bị thay thế vì GOFA luôn gửi message đầy đủ. Byte gốc được chuyển tiếp trước khi giải mã. Đây là luồng best-effort, chưa có ACK/replay.
- Khi quảng bá BLE thất bại (ví dụ đã đủ số kết nối), firmware thử lại mỗi 1 giây.

## 6. Packet thử bằng BLE scanner

Ghi dạng HEX:

| Characteristic | Packet | Kết quả |
| --- | --- | --- |
| `0x3030` | `08 05` | Giới hạn 50 |
| `0x3031` | `08 25` | Tốc độ 37 (mapping tạm) |
| `0x3030` | `08 05 10 20 18 AC 02` | Giới hạn 50, camera ID 32, 300 m |
| `0x3033` | `08 01 10 02` | Overspeed true, soundType 2 (tạm) |
| `0x3033` | `08 00` | Xóa cờ overspeed của GOFA |

Ghi packet rỗng vào `0x3030` hoặc `0x3031` sẽ đặt lại message tương ứng về 0. Bản không màn hình chỉ lưu cờ overspeed nhận từ GOFA, không phát cảnh báo.

## 7. Tài liệu tham khảo

- [GOFA HUD Platform](https://hud.platform.gofa.vn/docs)
- [NimBLEServerCallbacks](https://h2zero.github.io/NimBLE-Arduino/class_nim_b_l_e_server_callbacks.html)
- [NimBLECharacteristicCallbacks](https://h2zero.github.io/NimBLE-Arduino/class_nim_b_l_e_characteristic_callbacks.html)

## 8. Kiểm tra

Đã build với board ESP32 Dev Module và nạp firmware. Ứng dụng Android PoC đã kết nối và subscribe service mirror thành công.

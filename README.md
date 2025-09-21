# STM32F103C8T6 SPI Master giao tiếp MAX7219

Dự án này sử dụng **STM32F103C8T6 (Blue Pill)** làm **SPI Master** để giao tiếp với **MAX7219** điều khiển LED 7 đoạn.  
Chương trình gửi một byte dữ liệu là số `7` sang MAX7219, LED sẽ hiển thị số `7` và đồng thời UART (USART1, baudrate 115200) in ra terminal thông báo:


---

## Kết nối phần cứng

| STM32F103C8T6 | MAX7219   |
|---------------|-----------|
| PA5 (SPI1_SCK)| CLK       |
| PA7 (SPI1_MOSI)| DIN      |
| PA4 (GPIO)    | CS/LOAD   |
| 5V            | VCC       |
| GND           | GND       |

**UART Debug:**  
- PA9 (USART1_TX) → RX USB-UART  
- PA10 (USART1_RX) → TX USB-UART  

---

## Cấu hình MAX7219

- Normal operation: `0x0C = 0x01`  
- Decode mode (BCD cho 8 digit): `0x09 = 0xFF`  
- Scan limit (8 digit): `0x0B = 0x07`  
- Intensity (độ sáng trung bình): `0x0A = 0x08`  
- Display test off: `0x0F = 0x00`  

---



- LED 7 đoạn hiển thị số **7** ở digit 1.  
- Terminal in ra log:  

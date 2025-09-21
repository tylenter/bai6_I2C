CÁC BƯỚC THỰC HIỆN:
1. Cấu hình GPIO:
   - PB6: I2C1_SCL
   - PB7: I2C1_SDA
   - PA9: USART1_TX
   - PA10: USART1_RX
   - 
  <img width="1202" height="359" alt="image" src="https://github.com/user-attachments/assets/a16ee183-e5fc-499b-bfcb-2ab90c345d7b" />

2. Cấu hình I2C1:
   - Clock = 100kHz.
   - Chế độ: I2C mode.
   - Địa chỉ: 7 bit.
   - Enable ACK.
  
<img width="895" height="274" alt="image" src="https://github.com/user-attachments/assets/42058009-f47c-47fc-a643-afa4dad7a72b" />

3. Cấu hình USART1:
  - Baudrate = 9600.
  - Word length = 8 bit.
  - Stop bit = 1.
  - Parity = none.
  - Mode: Tx.

    <img width="929" height="300" alt="image" src="https://github.com/user-attachments/assets/bb6896eb-d618-4e6b-b21b-e7ef4116fc68" />

4. Hàm gửi dữ liệu USART:
   
<img width="833" height="217" alt="image" src="https://github.com/user-attachments/assets/bba69a7e-d5ef-47a2-9bda-f07b620b1729" />

5. Hàm delay:

<img width="637" height="110" alt="image" src="https://github.com/user-attachments/assets/a43f7136-692e-4c10-bf62-ebae94ef1c98" />

6. Các hàm hỗ trợ chuyển đổi BCD:

<img width="652" height="157" alt="image" src="https://github.com/user-attachments/assets/d239f8dc-1fcf-46ec-8fc7-90b6f964e833" />

7. Hàm ghi va đọc thời gian vào DS1307:

<img width="1419" height="590" alt="image" src="https://github.com/user-attachments/assets/1756fe34-4680-4aad-81a7-679ff9bbeab8" />

<img width="1175" height="598" alt="image" src="https://github.com/user-attachments/assets/0251f8b1-8024-4771-ae2b-27c324b2a3de" />

8. Chương trình chính:

<img width="1082" height="381" alt="image" src="https://github.com/user-attachments/assets/a9ac3973-faf7-443d-86aa-6ab8f497f1b5" />

9. Kết quả:
   - STM32 I2C DS1307 RTC
   - Time: 13:55:00 Date: 21/09/2025
   - Thời gian tăng dần





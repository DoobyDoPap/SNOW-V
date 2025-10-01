# SNOW-V Cipher on STM32F407VET6

## Overview
This project implements the **SNOW-V stream cipher** on the STM32F407VET6 microcontroller.  
SNOW-V is a synchronous stream cipher designed for secure and efficient encryption, well-suited for lightweight hardware platforms like STM32.

---

## Features
- Full SNOW-V cipher implementation in C  
- Key and IV initialization support  
- Data encryption functionality  
- Optimized for STM32F407VET6  

---

## Hardware Requirements
- STM32F407VET6 development board  
- USB to UART module (optional, for debugging/serial communication)  
- Power supply for the board  

---

## Software Requirements
- STM32CubeIDE (recommended) or any ARM GCC-based toolchain  
- STM32F4 HAL drivers  

---

## Usage
1. Clone this repository to your local machine.  
2. Open the project in STM32CubeIDE.  
3. Build and flash the firmware to the STM32F407VET6 board.  
4. Run the project to perform encryption and decryption using SNOW-V.  

---

## References
- [SNOW-V Cipher Specification](https://eprint.iacr.org/2018/1143.pdf)  
- [STM32F4 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00031020-stm32f405-415-stm32f407-417-stm32f427-437-and-stm32f429-439-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)  

---

## License
This project is open-source and free to use for educational and research purposes.  

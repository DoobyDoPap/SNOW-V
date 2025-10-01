/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* ---------- AES S-Box (standard) ---------- */
static const u8 AES_SBOX[256] = {
  0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
  0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
  0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
  0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
  0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
  0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
  0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
  0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
  0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
  0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
  0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
  0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
  0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
  0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
  0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
  0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
static inline u16 U16(u8 hi, u8 lo) { return ((u16)hi << 8) | lo; }
static inline u32 U32(u16 hi, u16 lo){ return ((u32)hi << 16) | lo; }
static inline u16 mul_x(u16 v, u16 c)     { return (v & 0x8000) ? (u16)((v<<1) ^ c) : (u16)(v<<1); }
static inline u16 mul_x_inv(u16 v, u16 d) { return (v & 0x0001) ? (u16)((v>>1) ^ d) : (u16)(v>>1); }
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
static inline u8 xtime(u8 x){ return (u8)((x<<1) ^ ((x>>7)*0x1b)); }


static void aes_round(u32 out[4], const u32 in[4], const u32 rk[4])
{
    u8 s[16];
    for (int c=0;c<4;c++){
        u32 w=in[c];
        s[0+4*c]=(u8)(w      &0xff);
        s[1+4*c]=(u8)((w>>8) &0xff);
        s[2+4*c]=(u8)((w>>16)&0xff);
        s[3+4*c]=(u8)((w>>24)&0xff);
    }

    /* SubBytes */
    for (int i=0;i<16;i++) s[i]=AES_SBOX[s[i]];

    /* ShiftRows (left by row index) */
    u8 t[16];
    for (int c=0;c<4;c++){
        t[0+4*c]=s[0+4*c];
        t[1+4*c]=s[1+4*((c+1)&3)];
        t[2+4*c]=s[2+4*((c+2)&3)];
        t[3+4*c]=s[3+4*((c+3)&3)];
    }

    /* MixColumns */
    for (int c=0;c<4;c++){
        u8 a0=t[0+4*c], a1=t[1+4*c], a2=t[2+4*c], a3=t[3+4*c];
        u8 m0 = xtime(a0 ^ a1) ^ a0 ^ a2 ^ a3;
        u8 m1 = xtime(a1 ^ a2) ^ a1 ^ a3 ^ a0;
        u8 m2 = xtime(a2 ^ a3) ^ a2 ^ a0 ^ a1;
        u8 m3 = xtime(a3 ^ a0) ^ a3 ^ a1 ^ a2;
        t[0+4*c]=m0; t[1+4*c]=m1; t[2+4*c]=m2; t[3+4*c]=m3;
    }

    /* AddRoundKey and repack */
    for (int c=0;c<4;c++){
        u32 w = ((u32)t[0+4*c]) | ((u32)t[1+4*c]<<8) | ((u32)t[2+4*c]<<16) | ((u32)t[3+4*c]<<24);
        out[c] = w ^ rk[c];
    }
}

typedef struct {
    u16 A[16], B[16];   /* 16×16-bit each (two LFSRs)           */
    u32 R1[4], R2[4], R3[4]; /* FSM registers (4×32 bits each)  */
    u32 K1[4], K2[4];   /* two 128-bit AES round keys (fixed during run) */
} snowv_t;

static void fsm_update(snowv_t *st)
{
    u32 oldR1[4]; memcpy(oldR1, st->R1, sizeof(oldR1));

    for (int i=0;i<4;i++){
        u32 t2 = U32(U16(st->B[2*i+9], st->B[2*i+8]),
                     U16(st->B[2*i+11],st->B[2*i+10]));
        st->R1[i] = (u32)( (t2 - st->R3[i]) + st->R2[i] );
    }

    u32 tmp[4];
    aes_round(tmp, st->R2, st->K2); memcpy(st->R3, tmp, sizeof(tmp));
    aes_round(tmp, oldR1, st->K1); memcpy(st->R2, tmp, sizeof(tmp));
}

static void lfsr_update(snowv_t *st)
{
    for (int i=0;i<8;i++){
        u16 u = mul_x(st->A[0], 0x990f) ^ st->A[1] ^ mul_x_inv(st->A[8], 0xcc87) ^ st->B[0];
        u16 v = mul_x(st->B[0], 0xc963) ^ st->B[3] ^ mul_x_inv(st->B[8], 0xe4b1) ^ st->A[0];

        /* shift */
        for (int j=0;j<15;j++){ st->A[j] = st->A[j+1]; st->B[j] = st->B[j+1]; }
        st->A[15] = u;
        st->B[15] = v;
    }
}


static void snowv_keystream(snowv_t *st, u8 z[16])
{
    for (int i=0;i<4;i++){
        u32 t1 = U32(U16(st->B[2*i+9], st->B[2*i+8]),
                     U16(st->B[2*i+11],st->B[2*i+10]));
        u32 v = (t1 + st->R1[i]) ^ st->R2[i];
        z[4*i+0] = (u8)(v      &0xff);
        z[4*i+1] = (u8)((v>>8) &0xff);
        z[4*i+2] = (u8)((v>>16)&0xff);
        z[4*i+3] = (u8)((v>>24)&0xff);
    }
    fsm_update(st);
    lfsr_update(st);
}

static void snowv_keyiv_setup(snowv_t *st, const u8 key[32], const u8 iv[16])
{
    memset(st, 0, sizeof(*st));

    /* LFSR init */
    for (int i=0;i<8;i++){
        st->A[i]     = U16(iv[2*i],   iv[2*i+1]);
        st->A[i+8]   = 0;
        st->B[i]     = 0;
        st->B[i+8]   = U16(key[2*i+16], key[2*i+17]); /* upper 128 bits of key */
    }

    /* Fixed AES round keys are zero in the reference structure (they act as “AddRoundKey” constants).
       You can change K1/K2 if you adopt a different binding, but spec uses zeroed K1,K2 during init & run. */
    for (int i=0;i<4;i++){ st->K1[i]=0; st->K2[i]=0; }

    /* Warm-up: 16 steps; A[8..15] ^= z; inject key to R1 on steps 14 & 15 */
    for (int r=0;r<16;r++){
        u8 z[16]; snowv_keystream(st, z);
        for (int j=0;j<8;j++)
            st->A[j+8] ^= U16(z[2*j+1], z[2*j]);

        if (r==14){
            for (int j=0;j<4;j++){
                u16 hi = U16(key[4*j+0], key[4*j+1]);
                u16 lo = U16(key[4*j+2], key[4*j+3]);
                st->R1[j] ^= U32(hi, lo);
            }
        }
        if (r==15){
            for (int j=0;j<4;j++){
                u16 hi = U16(key[4*j+16+0], key[4*j+16+1]);
                u16 lo = U16(key[4*j+16+2], key[4*j+16+3]);
                st->R1[j] ^= U32(hi, lo);
            }
        }
    }

    /* Reset FSM after warm-up per spec (R1=R2=R3=0) before real output. */
    for (int i=0;i<4;i++){ st->R1[i]=0; st->R2[i]=0; st->R3[i]=0; }
}

static void snowv_crypt(snowv_t *st, const u8 *in, u8 *out, size_t len)
{
    u8 z[16];
    while (len){
        snowv_keystream(st, z);
        size_t n = len < 16 ? len : 16;
        for (size_t i=0;i<n;i++) out[i] = in[i] ^ z[i];
        in += n; out += n; len -= n;
    }
}

static void hex(const u8 *b, size_t n){ for (size_t i=0;i<n;i++) printf("%02x", b[i]); }


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
	u8 key[32] = {
	        0x00,0x11,0x22,0x33, 0x44,0x55,0x66,0x77,
	        0x88,0x99,0xaa,0xbb, 0xcc,0xdd,0xee,0xff,
	        0x0f,0x1e,0x2d,0x3c, 0x4b,0x5a,0x69,0x78,
	        0x87,0x96,0xa5,0xb4, 0xc3,0xd2,0xe1,0xf0
	    };
	u8 iv[16]  = {
	        0x00,0x01,0x02,0x03, 0x04,0x05,0x06,0x07,
	        0x08,0x09,0x0a,0x0b, 0x0c,0x0d,0x0e,0x0f
	    };

    snowv_t ctx;
    snowv_keyiv_setup(&ctx, key, iv);

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  for (int i=0;i<3;i++){
          u8 z[16]; snowv_keystream(&ctx, z);
         //
        //printf("z[%d] = ", i); hex(z,16); printf("\n");
      }
  uint8_t msg[128];
  size_t mlen = sizeof(msg);
  u8 ct[64], pt[64];

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
	  HAL_UART_Transmit(&huart1,msg,mlen,HAL_MAX_DELAY);

	  snowv_keyiv_setup(&ctx, key, iv); 
	  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);
	  snowv_crypt(&ctx, (const u8*)msg, ct, mlen);
	  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);
	  
	  printf("CT = %u\r\n",ct); 
	  HAL_Delay(4000);

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin : PC8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */


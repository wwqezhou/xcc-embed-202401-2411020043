#include "app.h"
#include "tim.h"
#include <stdbool.h>

#if LAB3_PROFILE == FAST_BLINK
#define HALF_PERIOD 200U
#else
#define HALF_PERIOD 500U
#endif

static volatile uint32_t app_ticks;
static volatile bool key_edge;

void HAL_GPIO_EXTI_Callback(uint16_t pin)
{
  if (pin == KEY_Pin) key_edge = true;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
  if (timer->Instance == TIM6) ++app_ticks;
}

static bool take_edge(void)
{
  uint32_t mask = __get_PRIMASK();
  __disable_irq();
  bool edge = key_edge;
  key_edge = false;
  __set_PRIMASK(mask);
  return edge;
}

/* A falling edge starts sampling. Only a stable release rearms the key. */
static bool key_pressed(uint32_t elapsed)
{
  static bool sampling, held;
  static unsigned low_count, high_count;
  if (take_edge()) sampling = true;
  if (!sampling) return false;
  if (elapsed != 1U) low_count = high_count = 0;

  if (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET) {
    high_count = 0;
    if (!held && ++low_count == 20U) {
      held = true;
      return true;
    }
  } else {
    low_count = 0;
    if (++high_count == 20U) {
      sampling = held = false;
      high_count = 0;
    }
  }
  return false;
}

void App_Start(void)
{
#if LAB3_PROFILE == ARR_TEST
  __HAL_TIM_SET_AUTORELOAD(&htim6, 1999U);
#endif
  __HAL_TIM_CLEAR_FLAG(&htim6, TIM_FLAG_UPDATE);
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
  if (HAL_TIM_Base_Start_IT(&htim6) != HAL_OK) Error_Handler();
}

void App_Run(void)
{
  static bool blinking;
  static uint32_t last_sample, last_toggle;
  uint32_t now = app_ticks;
  uint32_t elapsed = now - last_sample;
  if (elapsed == 0U) return;
  last_sample = now;

  if (key_pressed(elapsed)) {
    blinking = !blinking;
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
    last_toggle = now;
  }
  if (blinking && now - last_toggle >= HALF_PERIOD) {
    uint32_t intervals = (now - last_toggle) / HALF_PERIOD;
    last_toggle += intervals * HALF_PERIOD;
    if (intervals & 1U) HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
  }
}

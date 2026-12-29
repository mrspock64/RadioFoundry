// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Lars-Erik Karlsson
#include "fsmc_keypad.h"
#include <assert.h>
#include <stdio.h>
GPIO_TypeDef mock_a,mock_d,mock_e;
static int lock, step;
static unsigned delays[7];
static void take(void){assert(!lock);lock=1;}
static void give(void){assert(lock);lock=0;}
void hal_delay_us(unsigned us){
 assert(lock && step<7);
 delays[step]=us;
 // During each row drive, simulate one corresponding column.
 if(step==1){assert(((mock_a.MODER>>12)&3)==1); assert(mock_a.BSRR==(1u<<6));
  mock_d.IDR=GPIO_PIN_14; mock_e.IDR=0;
#if UVF_KEYPAD_TEST == 1
  assert(((mock_a.OSPEEDR>>12)&3)==0 && !(mock_a.OTYPER&(1u<<6)));
#else
  assert(((mock_a.OSPEEDR>>12)&3)==3 && (mock_a.OTYPER&(1u<<6)));
#endif
 }else if(step==3){mock_d.IDR=GPIO_PIN_15; mock_e.IDR=0;}
 else if(step==5){mock_d.IDR=0;mock_e.IDR=1u<<7;}
 step++;
}
int main(void){
 static const uint8_t m[3][8]={{1,2,3,4,5,6,0,10},{15,12,13,7,8,9,11,14},{20,21,22,23,24,25,26,27}};
 const stm32_fsmc_keypad_cfg_t cfg={.row_port={GPIOA,GPIOD,GPIOD},.row_pin={1u<<6,1u<<2,1u<<3},.rows=3,.matrix=m,.lock=take,.unlock=give};
 uint8_t raw[3]={0};
 mock_a.OSPEEDR=3u<<12;mock_a.OTYPER=1u<<6;
 mock_d.OSPEEDR=~0u;mock_d.OTYPER=~0u;
 assert(stm32_fsmc_keypad_scan(&cfg,raw)==((1u<<1)|(1u<<12)|(1u<<24)));
 assert(raw[0]==1 && raw[1]==2 && raw[2]==16);
 assert(step==7 && !lock);
 assert(delays[0]==1 && delays[1]==(UVF_KEYPAD_TEST==2?30:5) && delays[2]==2 && delays[3]==5 && delays[4]==2 && delays[5]==5 && delays[6]==2);
 assert(((mock_a.MODER>>12)&3)==0 && ((mock_a.PUPDR>>12)&3)==2);
 assert(((mock_d.MODER>>4)&15)==0 && ((mock_d.PUPDR>>4)&15)==10);
 assert((mock_d.OSPEEDR&0xF0)==0xF0 && (mock_d.OTYPER&12)==12);
 assert((mock_d.MODER&3)==2 && ((mock_e.MODER>>14)&3)==2);
 printf("mode %d: PASS (mock register and sequence checks)\n",UVF_KEYPAD_TEST);
}

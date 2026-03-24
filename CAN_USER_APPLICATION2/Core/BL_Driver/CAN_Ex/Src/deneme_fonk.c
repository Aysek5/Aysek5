/*
 * deneme_fonk.c
 *
 *  Created on: Feb 4, 2026
 *      Author: PC002
 */
#include "deneme_fonk.h"

void crc_deneme_fonksiyonu(uint8_t data, uint8_t polinom)
{
	uint8_t crc = data << 3; // polinom -1 kadar dataya 0 eklendi.

	for(int i=0;i<4;i++)
	{
		if(crc &= 0x8)
		crc ^= polinom;

		crc <<=1;


	}

	return (crc >> 1) & 0x7;



}


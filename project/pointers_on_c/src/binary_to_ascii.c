/**
  ******************************************************************************
  * @file           : void_retrun.c
  * @author         : Administrator
  * @brief          : None
  * @attention      : None
  * @date           : 2024/12/21
  ******************************************************************************
  */

#include <stdlib.h>
#include <stdio.h>

void binary_to_ascii( unsigned int value )
{
    unsigned int     quotient;

    quotient = value / 10;
    if( quotient != 0 )
        binary_to_ascii( quotient );
    putchar( value % 10 + '0' );
}

int main( void )
{
    binary_to_ascii( 4267 );

    printf("the end of main!\n");

    return;
}
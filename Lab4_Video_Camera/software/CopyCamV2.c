//----------------------------------------------------------------------------------
//	CopyCam.c
//
//----------------------------------------------------------------------------------

#include <stdio.h>
#include "APP_CamParam.h"
#include "altera_avalon_performance_counter.h"


S_IP_INIT	Sparam;

//#define   USE_FLOAT

// Choisir l'exposition en fonction de la luminosité
// valeur entre 0x0800 et 0x6000 par pas de 0x0100 ou 0x1000
#define		EXPO_TIME	0x600

int		main()
//---------------------------------------------------------
//---------------------------------------------------------
{
	int nerr;	uint16  Version;

	printf("\n -----------  Hello from Nios II.  Test LCD + Camera VT  -------------   \n");

	Sparam.ImgNbrPx = CAM_NBPIX;	Sparam.ImgNbrLn = CAM_NBLIN;	// taille de l'image du capteur
	Sparam.AfiNbrPx = FEN_NBPIX;	Sparam.AfiNbrLn = FEN_NBLIN;	// taille de l'affichage
	Sparam.AfiZoom  = 1;			Sparam.CamFocus = 0;
	Sparam.Expotime = EXPO_TIME;	Sparam.Expogain = 0x0200;
	Sparam.Color	= COLOR_BGR_FOND;

	DE10Sys_Initialize(&Sparam, &Version);

	printf("\n         --- LCD Hard IP version read = 0x%04X  \n", Version & 0x0FFFF);

	nerr  = DE10Sys_InitInterupt();		// init des interruptions boutons, switchs
	nerr += DE10Sys_InitTactile( );		// init des interruptions ecran tactile
										//
	if (nerr == 0) {
		DE10Sys_AffiEnable();
		Affi_Pattern();
		DE10CAM_RunCapture();			// activer la caméra
		App_UserLoop(&Sparam);
	}
	else
		printf("\n  ++++++ erreur d'initialisation des interruptions  ++++++ \n\n");

	printf("\n -----------  Fin de l'application  -------------   \n");

	return 0;
}

volatile int	*MyIP_Addres;

void	My_Copy(void);
void	Convert_BlackAndWhite(void);
void	Improve_Contrast_Soft(void);
void	Improve_Contrast_IpHard(void);

// When computing Luminance, ...
// Set this value to 1 for 'float' coef or 10 for 'int' coef
#define	MAX_LAP	10

void	App_UserLoop(S_IP_INIT* param)
//---------------------------------------------------------
//---------------------------------------------------------
{	alt_u64 counter;	float ImgparSec;
	int nblap, time;

	MyIP_Addres = (int*)MYIP_BUSMAP;

	while (1) {
		PERF_RESET(PERFCOUNTER_BASE);
		PERF_START_MEASURING(PERFCOUNTER_BASE);
		PERF_BEGIN(PERFCOUNTER_BASE, 1);
		nblap = MAX_LAP;
		do {
			My_Copy();
			//Convert_BlackAndWhite();
			//Improve_Contrast_Soft();
			//Improve_Contrast_IpHard();
		} 
		while (--nblap > 0);
		PERF_END(PERFCOUNTER_BASE, 1);
		counter = perf_get_section_time((void*)PERFCOUNTER_BASE, 1);
		time = (counter / 1000) / 10;
		printf("Number of cycles = %lld  -    ", counter);
		ImgparSec = (float)50 / ((float)time / 1000);
		printf("%2.2f images / sec\n", ImgparSec);
	}
}

void	My_Copy(void)
//---------------------------------------------------------
//---------------------------------------------------------
{	uint32 curpix, newpix, *adpixin, *adpixout;
    int nlin, ncol;

    for (nlin = 0; nlin < FEN_NBLIN; nlin++) {
		// address of pixel on left Image
		adpixin = (uint32*)DE10Affi_GetAdresse(0, nlin);
		// address of pixel on right Image
		adpixout = adpixin + DST_DEBPIX;     // 400 pixels further
    	for (ncol = 0; ncol < FEN_NBPIX; ncol++) {
			// Read original pixel (left Image)
			curpix = *adpixin++;
			// Compute value of new pixel = luminance
			newpix = curpix;	// just a copy
			// Write new pixel on right Image
			*adpixout++ = newpix;
    	}
    }
}

void	Convert_BlackAndWhite(void)
//---------------------------------------------------------
// Remove comments and complete the function
// Use the My_Copy() function as a guide
//---------------------------------------------------------
{
/*	uint32 curpix, newpix, *adpixin, *adpixout;
	int nlin, ncol, b, g, r, lum;	float Y;

	for (nlin = 0; nlin < FEN_NBLIN; nlin++) {
		for (ncol = 0; ncol < FEN_NBPIX; ncol++) {
		}
	}
*/
}

void	Improve_Contrast_Soft(void)
//---------------------------------------------------------
// Remove comments and complete the function
// Use the Convert_BlackAndWhite() function as a guide
//---------------------------------------------------------
{
/*	uint32 curpix, newpix, *adpixin, *adpixout;
	static int  ifact, oldymin;			int  ymin,ymax;
	int  nlin, ncol, b, g, r, lum;		float Y;


	for (nlin = 0; nlin < FEN_NBLIN; nlin++) {
		for (ncol = 0; ncol < FEN_NBPIX; ncol++) {
		}
	}
*/
}

void	Improve_Contrast_IpHard(void)
//---------------------------------------------------------
// Remove comments and complete the function
//---------------------------------------------------------
{
/*	volatile uint32	*AdrIp;
	uint32 curpix, newpix, *adpixin, *adpixout;
	int  nlin, ncol;

	for (nlin = 0; nlin < FEN_NBLIN; nlin++) {
		for (ncol = 0; ncol < FEN_NBPIX; ncol++) {
		}
	}
*/
}

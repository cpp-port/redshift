//
//  redshift.cpp
//  app_core_ambient
//
//  Created by Camilo Sasuke on 2021-06-21 19:11 BRT <3ThomasBS_!!
//  Copyright (c) 2021 Camilo Sasuke Thomas Borregaard Soerensen. All rights reserved.
//
#include "platform.h"


#ifdef _WIN32


//#include "acme/_operating_system.h"

#include "gamma-w32gdi.h"


#elif (defined(LINUX) || defined(FREEBSD) || defined(OPENBSD) || defined(__SUNOS__)) && (defined(HAS_X11))


#include "redshift/gamma-randr.h"


#elif defined(MACOS)


#include "redshift/gamma-quartz.h"


#else


#include "gamma-unsupported.h"


#endif

#include "redshift/gamma.h"

#include <stdlib.h>


redshift_state_t * redshift_alloc()
{

   return (redshift_state_t * )calloc(1, sizeof(redshift_state_t));

}


void redshift_destroy(redshift_state_t *p)
{

   free(p);

}

int redshift_is_supported(const redshift_state_t *state)
{
   return state && state->supported ? 1 : 0;
}

int redshift_is_supported()
{
#if defined(_WIN32) || defined(LINUX) || defined(FREEBSD) || defined(OPENBSD) || defined(__SUNOS__) || defined(MACOS)
   return 1;
#else
   return 0;
#endif
}



//
//CLASS_DECL_REDSHIFT color_setting_t * redshift_color_setting_alloc()
//{
//   return (color_setting_t *)malloc(sizeof(color_setting_t));
//}
//CLASS_DECL_REDSHIFT void redshift_color_setting_destroy(color_setting_t * p)
//{
//
//   free(p);
//
//}
//
//

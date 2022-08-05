/*****************************************************************************\
 *                                  Malcolm                                  *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                  Released under Artisan Software Licence                  *
\*****************************************************************************/

#ifndef INC__MALCOLM_ERR_H
#define INC__MALCOLM_ERR_H

#include <uni/err.h>

#define CHECKORDIE(_expr) do{if(_expr){}else{uni_perror( "Expression failed: " #_expr);uni_die( );}}while(0)

#endif /* INC__MALCOLM_ERR_H */

/*****************************************************************************\
 *                                  Malcolm                                  *
 *                                                                           *
 *                        Copyright (C) 2022 Aquefir.                        *
 *                  Released under Artisan Software Licence                  *
\*****************************************************************************/

#include "main.h"

#define BUFDATA "Good morning, Vietnam!\n"

const char * const addr = "163.172.97.156";
const u16 port = 3005;
const char * const bufdata = BUFDATA;
const ptri bufdata_sz = sizeof( BUFDATA );

struct event_base * main_event( void );
struct evbuffer * main_evbuffer( void );
struct evhttp * main_evhttp( struct event_base * );
void route_root( struct evhttp_request *, void * );

int main( int ac, char * av[] )
{
	struct event_base * const evbase = main_event( );
	struct evbuffer * const evbuf = main_evbuffer( );
	struct evhttp * const server = main_evhttp( evbase );
	int r;

	evhttp_set_cb( server, "/", route_root, (void *)evbuf );

	r = evhttp_bind_socket( server, addr, port );
	CHECKORDIE( r == 0 );

	uni_print( "Done with setup. Listening..." );

	/* this is the mainloop */
	event_base_dispatch( evbase );

	/* do cleanup */
	evhttp_free( server );
	event_base_free( evbase );

	return 0;
}

struct event_base * main_event( void )
{
	struct event_base * const ret = event_base_new( );
	CHECKORDIE( ret != NULL );

	return ret;
}

struct evbuffer * main_evbuffer( void )
{
	int r;
	struct evbuffer * const ret = evbuffer_new( );
	CHECKORDIE( ret != NULL );

	r = evbuffer_add( ret, (const void *)bufdata, bufdata_sz - 1 );
	CHECKORDIE( r == 0 );

	return ret;
}

struct evhttp * main_evhttp( struct event_base * evbase )
{
	struct evhttp * const ret = evhttp_new( evbase );
	CHECKORDIE( ret != NULL );

	return ret;
}

void route_root( struct evhttp_request * req, void * arg )
{
	int r;
	struct evbuffer * const buf = (struct evbuffer *)arg;

	uni_print( "Route '/' hit" );

	evhttp_send_reply( req, 200, "OK", buf );

	r = evbuffer_add( buf, (const void *)bufdata, bufdata_sz - 1 );
	CHECKORDIE( r == 0 );
}

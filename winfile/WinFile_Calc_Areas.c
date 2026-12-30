#include "general.h"
#include "winfile/WinFile.h"


/*==================================================================================*
 * void WinFile_Calc_Areas:															*
 *		Calculate the full and the file area of a window.							*
 *----------------------------------------------------------------------------------*
 * input:																			*
 * 		win			-> The window to handle.										*
 * 		full_area	-> The full area.												*
 * 		file_area	-> The file area.												* 
 * 		app			-> Application's descriptor.									*
 *----------------------------------------------------------------------------------*
 * returns: 																		*
 *      --																			*
 *==================================================================================*/

void WinFile_Calc_Areas( WINDOW *win, GRECT *full_area, GRECT *file_area, APPVar *app)
{
	GRECT work, dummy_file;
	int16 sb_width = ( win->status & WS_SIDEBAR) ? win->sidebar_width : 0;

	if( !file_area)
		file_area = &dummy_file;

	mt_wind_get_grect( win->handle, WF_WORKXYWH, &work, app->aes_global);

	if( full_area)
		*full_area = work;

	file_area->g_x = work.g_x + sb_width;
	file_area->g_y = work.g_y;
	file_area->g_w = work.g_w - sb_width;	
	file_area->g_h = work.g_h;

	if( win->status & WS_INFOBAR)
		file_area->g_h -= INFOBAR_HEIGHT;	
		
	if( win->status & WS_TOOLBAR)
	{
		file_area->g_y += TOOLBAR_HEIGHT;
		file_area->g_h -= TOOLBAR_HEIGHT;
	}	
		
	if( win->selected_tab->view_mode == LIST_MODE)
	{
		file_area->g_y += COLUMN_TITLE_HEIGHT;
		file_area->g_h -= COLUMN_TITLE_HEIGHT;
	}	
		
	if( win->status & WS_PATHBAR)
	{
		file_area->g_y += PATHBAR_HEIGHT;
		file_area->g_h -= PATHBAR_HEIGHT;
	}			
		
	if( win->status & WS_TABBAR)
		file_area->g_h -= TABBAR_HEIGHT;		
}


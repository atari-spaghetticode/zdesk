#include "general.h"
#include "ztext.h"
#include "icon/icon.h"
#include "file/file.h"

#define ALLOC_NDIRENTRIES (4)

/*==================================================================================*
 * int32 scan_desktop:																*
 *		Creates a list with the available drives and files in the "desktop" dir.	*
 *----------------------------------------------------------------------------------*
 * input:																			*
 * 		tab     	-> the target tab.												*
 * 		app			-> Application's descriptor.									*
 *----------------------------------------------------------------------------------*
 * return: 0 if ok else GEMDOS error code.											*
 *==================================================================================*/

int32 scan_desktop( TAB *tab, APPVar *app)
{
	int 	current_drv, drv, allocated_entries = 0;
	uint32 	drives, tmp_d;
	char 	*env_home, *txt;
	Entry 	*entry = NULL;
	int16	len, row = 0, column = 0;
	int32	error = -EERROR;

	mt_shel_envrn( &env_home, "HOME=", app->aes_global);

	/* Home directory exist? */
	if( env_home != NULL)
	{	
		strcpy( tab->directory, env_home);
		unix2dos( tab->directory);
	}	
	else
		strcpy( tab->directory, app->zdesk_path);

	len = ( int16)strlen( tab->directory) - 1;

	if( tab->directory[len] != '\\')
		strcat( tab->directory, "\\");

	strcat( tab->directory, "desktop");
	
	if( mychdir( tab->directory) != 0)
	{
 		if( Dcreate( tab->directory) == 0L)
 			mychdir( tab->directory);
 	}

	/* read contents of directory and build list */
	drives = Drvmap();

	tmp_d = drives;

	for( current_drv = 0; current_drv < 32; current_drv++, tmp_d >>= 1)
	{
		if( tmp_d & 0x1)
		{
			drv = 'A' + current_drv;
			
			if( strchr( app->pref.skip_drive, drv))
				continue;
		
			/* allocate new memory for entries if needed */
			if( tab->nbr_icons >= allocated_entries)
			{
				if( tab->nbr_icons == 0)
				{
					if(( tab->entry = ( Entry *)gmalloc( ALLOC_NDIRENTRIES * sizeof( Entry))) == NULL)
					{
						error = -ENOMEM;
						goto abort;
					}
				}
				else
				{
					if (( entry = ( Entry *)grealloc( tab->entry, ( allocated_entries + ALLOC_NDIRENTRIES) * sizeof( Entry))) == NULL)
					{
						error = -ENOMEM;
						goto abort;
					}

					tab->entry = entry;
				}

				allocated_entries += ALLOC_NDIRENTRIES;
			}
	
			/* fill out and add new entry */
			entry = &tab->entry[tab->nbr_icons];

			entry->thumbnail.fd_addr	= NULL;
			entry->next_selected 		= NULL;
			entry->file_size 			= 0;
			entry->m_time 				= 0;

			sprintf( entry->name, "%c:\\", drv);

			if( Dreadlabel( entry->name, entry->name_shown, ENTRY_NAME_SHOW_CHARS - 1) != 0)
			{
				if(( drv == 'A') || ( drv == 'B'))
					mt_rsrc_gaddr( R_STRING, FLOPPY, &txt, app->aes_global);
				else
					mt_rsrc_gaddr( R_STRING, DRIVE, &txt, app->aes_global);			

				sprintf( entry->name_shown, txt, drv);
			}
		

			entry->tsize[0] = '\0';
			entry->tdate[0] = '\0';

			entry->status		= ES_DRIVE;

			entry->icon_txt_w = entry->real_txt_w = get_text_width(( const char *)entry->name_shown);
	
			if( entry->icon_txt_w > tab->w_u - ( app->x_space << 1))
				entry->icon_txt_w = name_shorter( tab->w_u - ( app->x_space << 1), entry->name_shown);

			entry->box_pos.g_x = column * tab->w_u;
			entry->box_pos.g_y = row * tab->h_u;
			entry->box_pos.g_w = tab->w_u;
			entry->box_pos.g_h = tab->h_u;

			entry->icn_pos.g_x = entry->box_pos.g_x + (( tab->w_u - tab->icon_size + 1) >> 1);
			entry->icn_pos.g_y = entry->box_pos.g_y + app->y_space;
			entry->icn_pos.g_w = tab->icon_size;
			entry->icn_pos.g_h = tab->icon_size;
			
			entry->txt_pos.g_x = entry->box_pos.g_x + (( tab->w_u - entry->icon_txt_w + 1) >> 1);
			entry->txt_pos.g_y = entry->box_pos.g_y + tab->h_u - app->y_space - app->hcell;
			entry->txt_pos.g_w = entry->icon_txt_w;
			entry->txt_pos.g_h = app->hcell;
			
			set_icon( entry->name, entry, app);

			tab->nbr_icons++;

			if( tab->xpos_max - 1 >= column)
			{
				column++;
			}
			else
			{
				column = 0;
				row++;
			}
		}
	}

	if(( app->pref.ram_disk_option & RAMDISK_MOUNTASDRIVE) && ( check_file( "U:\\ram") & ES_DIR))
	{
		if( tab->nbr_icons >= allocated_entries)
		{
			if (( entry = ( Entry *)grealloc( tab->entry, ( allocated_entries + ALLOC_NDIRENTRIES) * sizeof( Entry))) == NULL)
			{
				error = -ENOMEM;
				goto abort;
			}
				
			tab->entry = entry;
			
			allocated_entries += ALLOC_NDIRENTRIES;
		}
	
		/* fill out and add new entry */
		entry = &tab->entry[tab->nbr_icons];
		
		entry->thumbnail.fd_addr	= NULL;
		entry->next_selected 		= NULL;
		entry->file_size 			= 0;
		entry->m_time 				= 0;
		
		mt_rsrc_gaddr( R_STRING, RAM_DISK, &txt, app->aes_global);
		
		strcpy( entry->name, "U:\\ram");
		strcpy( entry->name_shown, txt);		
		
		entry->tsize[0] = '\0';
		entry->tdate[0] = '\0';
		
		entry->status		= ES_DRIVE;
		
		entry->icon_txt_w = entry->real_txt_w = get_text_width(( const char *)entry->name_shown);
		
		if( entry->icon_txt_w > tab->w_u - ( app->x_space << 1))
			entry->icon_txt_w = name_shorter( tab->w_u - ( app->x_space << 1), entry->name_shown);
		
		entry->box_pos.g_x = column * tab->w_u;
		entry->box_pos.g_y = row * tab->h_u;
		entry->box_pos.g_w = tab->w_u;
		entry->box_pos.g_h = tab->h_u;
		
		entry->icn_pos.g_x = entry->box_pos.g_x + (( tab->w_u - tab->icon_size + 1) >> 1);
		entry->icn_pos.g_y = entry->box_pos.g_y + app->y_space;
		entry->icn_pos.g_w = tab->icon_size;
		entry->icn_pos.g_h = tab->icon_size;
		
		entry->txt_pos.g_x = entry->box_pos.g_x + (( tab->w_u - entry->icon_txt_w + 1) >> 1);
		entry->txt_pos.g_y = entry->box_pos.g_y + tab->h_u - app->y_space - app->hcell;
		entry->txt_pos.g_w = entry->icon_txt_w;
		entry->txt_pos.g_h = app->hcell;
		
		entry->icon			= ICON_RAMDISK;
		entry->mini_icon	= ICON_RAMDISK_MINI;
		
		tab->nbr_icons++;
		
		if( tab->xpos_max - 1 >= column)
		{
			column++;
		}
		else
		{
			column = 0;
			row++;
		}
	}

		/* Gespeicherte Desktop-Icon-Positionen wiederherstellen */
	{
		char desk_inf[MAX_PATH], line[MAX_PATH + 32], saved_name[MAX_PATH];
		int saved_x, saved_y, j;
		FILE *fp;

		zstrncpy(desk_inf, tab->directory, MAX_PATH - 15);
		if (desk_inf[strlen(desk_inf) - 1] != '\\')
			strcat(desk_inf, "\\");
		strcat(desk_inf, "desktop.inf");

		fp = fopen(desk_inf, "rb");
		if (fp != NULL)
		{
			while (fgets(line, sizeof(line), fp) != NULL)
			{
				if (sscanf(line, "%d|%d|%[^\r\n]", &saved_x, &saved_y, saved_name) == 3)
				{
					for (j = 0; j < tab->nbr_icons; j++)
					{
						if (strcmp(tab->entry[j].name, saved_name) == 0)
						{
							/* Position innerhalb des Bildschirms halten */
							if (saved_x < 0) saved_x = 0;
							if (saved_y < 0) saved_y = 0;
							if (saved_x > app->w - tab->entry[j].box_pos.g_w)
								saved_x = MAX(0, app->w - tab->entry[j].box_pos.g_w);
							if (saved_y > app->h - tab->entry[j].box_pos.g_h)
								saved_y = MAX(0, app->h - tab->entry[j].box_pos.g_h);

							tab->entry[j].box_pos.g_x = (int16)saved_x;
							tab->entry[j].box_pos.g_y = (int16)saved_y;

							tab->entry[j].icn_pos.g_x = tab->entry[j].box_pos.g_x + ((tab->w_u - tab->icon_size + 1) >> 1);
							tab->entry[j].icn_pos.g_y = tab->entry[j].box_pos.g_y + app->y_space;

							tab->entry[j].txt_pos.g_x = tab->entry[j].box_pos.g_x + ((tab->w_u - tab->entry[j].icon_txt_w + 1) >> 1);
							tab->entry[j].txt_pos.g_y = tab->entry[j].box_pos.g_y + tab->h_u - app->y_space - app->hcell;
							break;
						}
					}
				}
			}
			fclose(fp);
		}
	}
	
	return 0L;

abort:
	if( tab->entry)
		gfree(( void*)tab->entry);
	
	return error;
}



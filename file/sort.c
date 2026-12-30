#include "general.h"
#include "ztext.h"

static int16 sort_desc = FALSE;

static int cmp_entries_name( const void *obj_a, const void *obj_b)
{
	Entry *entry_a = (Entry *)obj_a;
	Entry *entry_b = (Entry *)obj_b;
	int cmp_val = strcasecmp( entry_a->name, entry_b->name);

	return sort_desc ? -cmp_val : cmp_val;
}

static int cmp_entries_size( const void *obj_a, const void *obj_b)
{
	Entry *entry_a = (Entry *)obj_a;
	Entry *entry_b = (Entry *)obj_b;
	int cmp_val;

	if ( entry_a->file_size < entry_b->file_size)
		cmp_val = -1;
	else if ( entry_a->file_size == entry_b->file_size)
		cmp_val = 0;
	else 
		cmp_val = 1;

	return sort_desc ? -cmp_val : cmp_val;
}

static int cmp_entries_date( const void *obj_a, const void *obj_b)
{
	Entry *entry_a = (Entry *)obj_a;
	Entry *entry_b = (Entry *)obj_b;
	int cmp_val;

	if( entry_a->m_time < entry_b->m_time)
		cmp_val = -1;
	else if( entry_a->m_time == entry_b->m_time)
		cmp_val = 0;
	else 
		cmp_val = 1;

	return sort_desc ? -cmp_val : cmp_val;
}


static int cmp_entries_dirsbeforefiles( const void *obj_a, const void *obj_b)
{
	Entry *entry_a = (Entry *)obj_a;
	Entry *entry_b = (Entry *)obj_b;
	int cmp_val;


	if( entry_a->icon == ICON_FOLDER)
		cmp_val = (( entry_b->icon == ICON_FOLDER) ? 0 : -1);
	else
		cmp_val = (( entry_b->icon == ICON_FOLDER) ?  1 :  0);

	return cmp_val;
} 


void sort_entries( TAB *tab)
{
	int16 nb_of_dirs = 0, nbr_icons = tab->nbr_icons;
	Entry *entry = tab->entry;

	sort_desc = tab->sort_descending;

	if( nbr_icons < 2)
		return;

	if( strcmp(( const char *)entry[0].name, "..") == 0)
	{
		nbr_icons--;
		entry = &tab->entry[1];

		if( nbr_icons < 2)
			return;
	}

	switch( tab->sortingmode)
	{
		case MENU_BAR_BY_NAME:
			if( tab->sort_dirs_before_files == TRUE) 
			{
				/* get number of directories */
				qsort( entry, nbr_icons, sizeof( Entry), cmp_entries_dirsbeforefiles);
				while(( nb_of_dirs < nbr_icons) && ( entry[nb_of_dirs].icon == ICON_FOLDER))
					nb_of_dirs++;
				/* sort directories */
				if(nb_of_dirs > 1)
					qsort( entry, nb_of_dirs, sizeof( Entry), cmp_entries_name);
				/* sort files */
				if( nbr_icons - nb_of_dirs > 1)
					qsort( &entry[nb_of_dirs], nbr_icons - nb_of_dirs, sizeof( Entry), cmp_entries_name);
			}
			else
				qsort( entry, nbr_icons, sizeof( Entry), cmp_entries_name);
			
			break;

		case MENU_BAR_BY_SIZE:
			if( tab->sort_dirs_before_files == TRUE) 
			{			
				/* get number of directories */
				qsort( entry, nbr_icons, sizeof(Entry), cmp_entries_dirsbeforefiles);
				while(( nb_of_dirs < nbr_icons) && ( entry[nb_of_dirs].icon == ICON_FOLDER))
					nb_of_dirs++;
				/* sort directories */
				if( nb_of_dirs > 1)
					qsort( entry, nb_of_dirs, sizeof(Entry), cmp_entries_size);
				/* sort files */
				if( nbr_icons - nb_of_dirs > 1)
					qsort(&entry[nb_of_dirs], nbr_icons - nb_of_dirs, sizeof(Entry), cmp_entries_size);
			}
			else
				qsort( entry, nbr_icons, sizeof( Entry), cmp_entries_size);

			break;

		case MENU_BAR_BY_DATE:	
			if( tab->sort_dirs_before_files == TRUE) 
			{			
				/* get number of directories */
				qsort( entry, nbr_icons, sizeof(Entry), cmp_entries_dirsbeforefiles);
				while(( nb_of_dirs < nbr_icons) && ( entry[nb_of_dirs].icon == ICON_FOLDER))
					nb_of_dirs++;
				/* sort directories */
				if( nb_of_dirs > 1)
					qsort( entry, nb_of_dirs, sizeof(Entry), cmp_entries_date);
				/* sort files */
				if( nbr_icons - nb_of_dirs > 1)
					qsort( &entry[nb_of_dirs], nbr_icons - nb_of_dirs, sizeof(Entry), cmp_entries_date);
			}
			else
				qsort( entry, nbr_icons, sizeof( Entry), cmp_entries_date);
			
			break;
		
		default:
			break;
	}
}

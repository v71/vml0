#pragma once

namespace vml
{

	///////////////////////////////////////////////////////////////////////////////////////
	// 2d geometric utilities

	namespace geo2d
	{

		///////////////////////////////////////////////////////////////////////////////////////
		// 2d utilities for handling 2d grids

		namespace grid
		{

			static const unsigned int TOPLEFTCORNER		= 0;
			static const unsigned int TOP				= 1;
			static const unsigned int TOPRIGHTCORNER	= 2;
			static const unsigned int RIGHT				= 3;
			static const unsigned int BOTTOMRIGHTCORNER = 4;
			static const unsigned int BOTTOM			= 5;
			static const unsigned int BOTTOMLEFTCORNER  = 6;
			static const unsigned int LEFT				= 7;
			static const unsigned int CENTER			= 8;

			// ------------------------------------------------------------------------------
			// get adjacent cells in a grid layout to the current cell
			// they are in total 9 , center cell is
			// current cell located at 4
			// N is 3x3 matrix holding offset
			// i and j are the current indices in the [ (ax,ay) , (bx,by) ] ranges
			// defining a rectangular grid starting at (ax,ay) and ending at (bx,by)

			static int GetN8(glm::ivec2 N[9], int i, int j, int ax, int ay, int bx, int by)
			{

				unsigned int mask = 0;

				if (i<ax) i = ax;
				if (i>bx) i = bx;
				if (j<ay) j = ay;
				if (j>by) j = by;

				if (i == ax) mask |= 1;
				if (i <  ax) mask |= 2;
				if (i >  ax) mask |= 4;

				if (j == ay) mask |= 8;
				if (j <  ay) mask |= 16;
				if (j >  ay) mask |= 32;

				if (i == bx) mask |= 64;
				if (i <  bx) mask |= 128;
				if (i >  bx) mask |= 256;

				if (j == by) mask |= 512;
				if (j <  by) mask |= 1024;
				if (j >  by) mask |= 2048;

				glm::ivec2 noaddr(-1, -1);

				// handle cases

				switch (mask)
				{

					case 0x489:

						// cell is in the upper left corner of the map (dec code 1161)
						// if (i == ax && j == ay)

						N[0] = noaddr;					 N[1] = noaddr;					N[2] = noaddr;
						N[3] = noaddr;			 	     N[4] = glm::ivec2(i, j);		N[5] = glm::ivec2(i + 1, j);
						N[6] = noaddr;			  	     N[7] = glm::ivec2(i, j + 1);	N[8] = glm::ivec2(i + 1, j + 1);

						return TOPLEFTCORNER;

					break;

					case 0x48C:

						// cell is at the top of the map ( dec code 1164 )
						// if (i>ax && i<bx && j == ay)

						N[0] = noaddr;					 N[1] = noaddr;					N[2] = noaddr;
						N[3] = glm::ivec2(i - 1, j);	 N[4] = glm::ivec2(i, j);		N[5] = glm::ivec2(i + 1, j);
						N[6] = glm::ivec2(i - 1, j + 1); N[7] = glm::ivec2(i, j + 1);	N[8] = glm::ivec2(i + 1, j + 1);

						return TOP;

					break;

					case 0x44C:

						// cell is in the upper right corner of the map ( dec code 1100 )
						// if (i == bx && j == ay)

						N[0] = noaddr;					 N[1] = noaddr;					N[2] = noaddr;
						N[3] = glm::ivec2(i - 1, j);	 N[4] = glm::ivec2(i, j);		N[5] = noaddr;
						N[6] = glm::ivec2(i - 1, j + 1); N[7] = glm::ivec2(i, j + 1);	N[8] = noaddr;

						return TOPRIGHTCORNER;

					break;

					case 0x464:

						// cell is at the right of the map ( dec code 1124 )
						// if (i == bx && j>ay && j<by)

						N[0] = glm::ivec2(i - 1, j - 1); N[1] = glm::ivec2(i, j - 1);	N[2] = noaddr;
						N[3] = glm::ivec2(i - 1, j); 	 N[4] = glm::ivec2(i, j);		N[5] = noaddr;
						N[6] = glm::ivec2(i - 1, j + 1); N[7] = glm::ivec2(i, j + 1);	N[8] = noaddr;

						return RIGHT;

					break;

					case 0x264:

						// cell is at the bottom right corner of the map ( dec code 612 )
						// if (i == bx && j == by)

						N[0] = glm::ivec2(i - 1, j - 1); N[1] = glm::ivec2(i, j - 1);	N[2] = noaddr;
						N[3] = glm::ivec2(i - 1, j);	 N[4] = glm::ivec2(i, j);		N[5] = noaddr;
						N[6] = noaddr;					 N[7] = noaddr;					N[8] = noaddr;

						return BOTTOMRIGHTCORNER;

					break;

					case 0x2A4:

						// cell is at the bottom of the map ( dec code 676 )
						// if (i>ax && i<bx && j == by)

						N[0] = glm::ivec2(i - 1, j - 1); N[1] = glm::ivec2(i, j - 1);	N[2] = glm::ivec2(i + 1, j - 1);
						N[3] = glm::ivec2(i - 1, j);     N[4] = glm::ivec2(i, j);       N[5] = glm::ivec2(i + 1, j);
						N[6] = noaddr;				     N[7] = noaddr;					N[8] = noaddr;

						return BOTTOM;

					break;

					case 0x2A1:

						// cell is at the bottom left corner of the map ( dec code 673 )
						// if (i == ax && j == by)

						N[0] = noaddr;					 N[1] = glm::ivec2(i, j - 1);	N[2] = glm::ivec2(i + 1, j - 1);
						N[3] = noaddr;					 N[4] = glm::ivec2(i, j);		N[5] = glm::ivec2(i + 1, j);
						N[6] = noaddr;					 N[7] = noaddr;					N[8] = noaddr;

						return BOTTOMLEFTCORNER;

					break;

					case 0x4A1:

						// cell is at the left of the map ( dec code 1185 )
						// if (i == ax && j>ay && j<by)

						N[0] = noaddr;				     N[1] = glm::ivec2(i, j - 1);	N[2] = glm::ivec2(i + 1, j - 1);
						N[3] = noaddr;				     N[4] = glm::ivec2(i, j);		N[5] = glm::ivec2(i + 1, j);
						N[6] = noaddr;				     N[7] = glm::ivec2(i, j + 1);	N[8] = glm::ivec2(i + 1, j + 1);

						return LEFT;

					break;

					default:

						// cell is fully inside the map
						//if ((j>ay && j<by) && (i>ax && i<bx))

						N[0] = glm::ivec2(i - 1, j - 1); N[1] = glm::ivec2(i, j - 1);	N[2] = glm::ivec2(i + 1, j - 1);
						N[3] = glm::ivec2(i - 1, j);	 N[4] = glm::ivec2(i, j);		N[5] = glm::ivec2(i + 1, j);
						N[6] = glm::ivec2(i - 1, j + 1); N[7] = glm::ivec2(i, j + 1);	N[8] = glm::ivec2(i + 1, j + 1);

						return CENTER;

					break;
				}

				// this never happens 

				return -1;
			}

			// ------------------------------------------------------------------------------
			// get adjacent cells in a diagonal layout to the current cell
			// they are in total 5 , center cell is
			// current cell located at 2
			// N is 3x3 matrix holding offset
			// i and j are the current indices in the [ (ax,ay) , (bx,by) ] ranges
			// defining a rectangular grid starting at (ax,ay) and ending at (bx,by)

			static int GetN4Diag(glm::ivec2 N[5], int i, int j, int ax, int ay, int bx, int by)
			{

				unsigned int mask = 0;

				if (i<ax) i = ax;
				if (i>bx) i = bx;
				if (j<ay) j = ay;
				if (j>by) j = by;

				if (i == ax) mask |= 1;
				if (i <  ax) mask |= 2;
				if (i >  ax) mask |= 4;

				if (j == ay) mask |= 8;
				if (j <  ay) mask |= 16;
				if (j >  ay) mask |= 32;

				if (i == bx) mask |= 64;
				if (i <  bx) mask |= 128;
				if (i >  bx) mask |= 256;

				if (j == by) mask |= 512;
				if (j <  by) mask |= 1024;
				if (j >  by) mask |= 2048;

				glm::ivec2 noaddr(-1, -1);

				// handle cases

				switch (mask)
				{

					case 0x489:

						// cell is in the upper left corner of the map (dec code 1161)
						// if (i == ax && j == ay)

						N[0] = noaddr;													N[1] = noaddr;
												 	     N[2] = glm::ivec2(i, j);		
						N[3] = noaddr;			  										N[4] = glm::ivec2(i + 1, j + 1);

						return TOPLEFTCORNER;

					break;

					case 0x48C:

						// cell is at the top of the map ( dec code 1164 )
						// if (i>ax && i<bx && j == ay)

						N[0] = noaddr;													N[1] = noaddr;
														 N[2] = glm::ivec2(i, j);		
						N[3] = glm::ivec2(i - 1, j + 1);								N[4] = glm::ivec2(i + 1, j + 1);

						return TOP;

					break;
	
					case 0x44C:

						// cell is in the upper right corner of the map ( dec code 1100 )
						// if (i == bx && j == ay)

						N[0] = noaddr;													N[1] = noaddr;
														 N[2] = glm::ivec2(i, j);		
						N[3] = glm::ivec2(i - 1, j + 1);								N[4] = noaddr;

						return TOPRIGHTCORNER;

					break;

					case 0x464:

						// cell is at the right of the map ( dec code 1124 )
						// if (i == bx && j>ay && j<by)

						N[0] = glm::ivec2(i - 1, j - 1);								N[1] = noaddr;
													 	 N[2] = glm::ivec2(i, j);		
						N[3] = glm::ivec2(i - 1, j + 1);								N[4] = noaddr;

						return RIGHT;

					break;

					case 0x264:

						// cell is at the bottom right corner of the map ( dec code 612 )
						// if (i == bx && j == by)

						N[0] = glm::ivec2(i - 1, j - 1);								N[1] = noaddr;
														 N[2] = glm::ivec2(i, j);		
						N[3] = noaddr;													N[4] = noaddr;

						return BOTTOMRIGHTCORNER;

					break;
	
					case 0x2A4:

						// cell is at the bottom of the map ( dec code 676 )
						// if (i>ax && i<bx && j == by)

						N[0] = glm::ivec2(i - 1, j - 1);								N[1] = glm::ivec2(i + 1, j - 1);
													     N[2] = glm::ivec2(i, j);       
						N[3] = noaddr;													N[4] = noaddr;

						return BOTTOM;

					break;

					case 0x2A1:

						// cell is at the bottom left corner of the map ( dec code 673 )
						// if (i == ax && j == by)

						N[0] = noaddr;													N[1] = glm::ivec2(i + 1, j - 1);
														 N[2] = glm::ivec2(i, j);		
						N[3] = noaddr;													N[4] = noaddr;

						return BOTTOMLEFTCORNER;

					break;

					case 0x4A1:

						// cell is at the left of the map ( dec code 1185 )
						// if (i == ax && j>ay && j<by)

						N[0] = noaddr;													N[1] = glm::ivec2(i + 1, j - 1);
													     N[2] = glm::ivec2(i, j);		
						N[3] = noaddr;													N[4] = glm::ivec2(i + 1, j + 1);

						return LEFT;

					break;

					default:

						// cell is fully inside the map
						//if ((j>ay && j<by) && (i>ax && i<bx))

						N[0] = glm::ivec2(i - 1, j - 1);								N[1] = glm::ivec2(i + 1, j - 1);
														 N[2] = glm::ivec2(i, j);		
						N[3] = glm::ivec2(i - 1, j + 1);								N[4] = glm::ivec2(i + 1, j + 1);

						return CENTER;

					break;
				}

				// this never happens 

				return -1;
			}
			
			// ------------------------------------------------------------------------------
			// get adjacent cells in a cross layout to the current cell
			// they are in total 5 , center cell is
			// current cell located at 2
			// N is 3x3 matrix holding offset
			// i and j are the current indices in the [ (ax,ay) , (bx,by) ] ranges
			// defining a rectangular grid starting at (ax,ay) and ending at (bx,by)

			static int GetN4Cross(glm::ivec2 N[5], int i, int j, int ax, int ay, int bx, int by)
			{

				unsigned int mask = 0;

				if (i<ax) i = ax;
				if (i>bx) i = bx;
				if (j<ay) j = ay;
				if (j>by) j = by;

				if (i == ax) mask |= 1;
				if (i <  ax) mask |= 2;
				if (i >  ax) mask |= 4;

				if (j == ay) mask |= 8;
				if (j <  ay) mask |= 16;
				if (j >  ay) mask |= 32;

				if (i == bx) mask |= 64;
				if (i <  bx) mask |= 128;
				if (i >  bx) mask |= 256;

				if (j == by) mask |= 512;
				if (j <  by) mask |= 1024;
				if (j >  by) mask |= 2048;

				glm::ivec2 noaddr(-1, -1);

				// handle cases

				switch (mask)
				{

					case 0x489:

						// cell is in the upper left corner of the map (dec code 1161)
						// if (i == ax && j == ay)

														 N[0] = noaddr;					
						N[1] = noaddr;			 	     N[2] = glm::ivec2(i, j);		N[3] = glm::ivec2(i + 1, j);
												  	     N[4] = glm::ivec2(i, j + 1);	

						return TOPLEFTCORNER;

					break;

					case 0x48C:

						// cell is at the top of the map ( dec code 1164 )
						// if (i>ax && i<bx && j == ay)

														 N[0] = noaddr;					
						N[1] = glm::ivec2(i - 1, j);	 N[2] = glm::ivec2(i, j);		N[3] = glm::ivec2(i + 1, j);
														 N[4] = glm::ivec2(i, j + 1);	

						return TOP;

					break;

					case 0x44C:

						// cell is in the upper right corner of the map ( dec code 1100 )
						// if (i == bx && j == ay)

														 N[0] = noaddr;	
						N[1] = glm::ivec2(i - 1, j);	 N[2] = glm::ivec2(i, j);		N[3] = noaddr;
														 N[4] = glm::ivec2(i, j + 1);	

						return TOPRIGHTCORNER;

					break;

					case 0x464:

						// cell is at the right of the map ( dec code 1124 )
						// if (i == bx && j>ay && j<by)

														 N[0] = glm::ivec2(i, j - 1);	
						N[1] = glm::ivec2(i - 1, j); 	 N[2] = glm::ivec2(i, j);		N[3] = noaddr;
														 N[4] = glm::ivec2(i, j + 1);	

						return RIGHT;

					break;

					case 0x264:

						// cell is at the bottom right corner of the map ( dec code 612 )
						// if (i == bx && j == by)

														 N[0] = glm::ivec2(i, j - 1);	
						N[1] = glm::ivec2(i - 1, j);	 N[2] = glm::ivec2(i, j);		N[3] = noaddr;
														 N[4] = noaddr;					

						return BOTTOMRIGHTCORNER;

					break;

					case 0x2A4:

						// cell is at the bottom of the map ( dec code 676 )
						// if (i>ax && i<bx && j == by)

														 N[0] = glm::ivec2(i, j - 1);	
						N[1] = glm::ivec2(i - 1, j);     N[2] = glm::ivec2(i, j);       N[3] = glm::ivec2(i + 1, j);
													     N[4] = noaddr;

						return BOTTOM;

					break;

					case 0x2A1:

						// cell is at the bottom left corner of the map ( dec code 673 )
						// if (i == ax && j == by)

														 N[0] = glm::ivec2(i, j - 1);	
						N[1] = noaddr;					 N[2] = glm::ivec2(i, j);		N[3] = glm::ivec2(i + 1, j);
														 N[4] = noaddr;

						return BOTTOMLEFTCORNER;

					break;

					case 0x4A1:

						// cell is at the left of the map ( dec code 1185 )
						// if (i == ax && j>ay && j<by)

													     N[0] = glm::ivec2(i, j - 1);	
						N[1] = noaddr;				     N[2] = glm::ivec2(i, j);		N[3] = glm::ivec2(i + 1, j);
													     N[4] = glm::ivec2(i, j + 1);	

						return LEFT;

					break;

					default:

						// cell is fully inside the map
						//if ((j>ay && j<by) && (i>ax && i<bx))

														 N[0] = glm::ivec2(i, j - 1);	
						N[1] = glm::ivec2(i - 1, j);	 N[2] = glm::ivec2(i, j);		N[3] = glm::ivec2(i + 1, j);
														 N[4] = glm::ivec2(i, j + 1);	

						return CENTER;

					break;
				}

				// this never happens 

				return -1;
			}

		} // end of grid namepsace

	} // end of geo2d namespace

} // end of namespace

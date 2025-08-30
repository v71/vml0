#pragma once


///////////////////////////////////////////////////////////////////////////////////////
// 2d geometric types

#include <vml2.0\math\2d\points.h>
#include <vml2.0\math\2d\lines.h>
#include <vml2.0\math\2d\rays.h>

///////////////////////////////////////////////////////////////
//  axis oriented bounding box

namespace vml
{
	namespace geo2d
	{

			/////////////////////////////////////////////////////////////////////////////
			// intersection between bounding boxes flags

			static const unsigned int AOBBOX_DISJOINT			 = 0;
			static const unsigned int AOBBOX_FIRST_INSIDE_SECOND = 1;
			static const unsigned int AOBBOX_SECOND_INSIDE_FIRST = 2;
			static const unsigned int AOBBOX_INTERSECTED		 = 3;

			///////////////////////////////////////////////////////////////////////////////
			// checks if a point is inside an axis aligned / axis oriented bounding box

			static bool IsPointInsideOrientedBox(const glm::vec2 &r0, const glm::vec2 &r1, const glm::vec2 &r2, const glm::vec2 &r3,
												 const glm::vec2 &v0, const glm::vec2 &v1, const glm::vec2 &v2, const glm::vec2 &v3,
												 const glm::vec2 &p,
												 float eps = vml::math::EPSILON)
			{
				if (-(p.x - r0.x) *v0.y + (p.y - r0.y) *v0.x > eps)
				if (-(p.x - r1.x) *v1.y + (p.y - r1.y) *v1.x > eps)
				if (-(p.x - r2.x) *v2.y + (p.y - r2.y) *v2.x > eps)
				if (-(p.x - r3.x) *v3.y + (p.y - r3.y) *v3.x > eps)
					return true;
				return false;
			}

			////////////////////////////////////////////////////////////////////////////
			// Checks if an oriented / axis aligned bounding box is entirely contained 
			// in another oriented / axis aligned bounding box

			static bool IsBoundingBoxInsideBoundingBox(const glm::vec2 &r0, const glm::vec2 &r1, const glm::vec2 &r2, const glm::vec2 &r3,
													   const glm::vec2 &v0, const glm::vec2 &v1, const glm::vec2 &v2, const glm::vec2 &v3,
													   const glm::vec2 &p0, const glm::vec2 &p1, const glm::vec2 &p2, const glm::vec2 &p3,
													   float eps = vml::math::EPSILON)
			{
				if (-(p0.x - r0.x) *v0.y + (p0.y - r0.y) *v0.x > eps)
				if (-(p0.x - r1.x) *v1.y + (p0.y - r1.y) *v1.x > eps)
				if (-(p0.x - r2.x) *v2.y + (p0.y - r2.y) *v2.x > eps)
				if (-(p0.x - r3.x) *v3.y + (p0.y - r3.y) *v3.x > eps)
				if (-(p1.x - r0.x) *v0.y + (p1.y - r0.y) *v0.x > eps)
				if (-(p1.x - r1.x) *v1.y + (p1.y - r1.y) *v1.x > eps)
				if (-(p1.x - r2.x) *v2.y + (p1.y - r2.y) *v2.x > eps)
				if (-(p1.x - r3.x) *v3.y + (p1.y - r3.y) *v3.x > eps)
				if (-(p2.x - r0.x) *v0.y + (p2.y - r0.y) *v0.x > eps)
				if (-(p2.x - r1.x) *v1.y + (p2.y - r1.y) *v1.x > eps)
				if (-(p2.x - r2.x) *v2.y + (p2.y - r2.y) *v2.x > eps)
				if (-(p2.x - r3.x) *v3.y + (p2.y - r3.y) *v3.x > eps)
				if (-(p3.x - r0.x) *v0.y + (p3.y - r0.y) *v0.x > eps)
				if (-(p3.x - r1.x) *v1.y + (p3.y - r1.y) *v1.x > eps)
				if (-(p3.x - r2.x) *v2.y + (p3.y - r2.y) *v2.x > eps)
				if (-(p3.x - r3.x) *v3.y + (p3.y - r3.y) *v3.x > eps)
					return true;
				return false;
			}

			////////////////////////////////////////////////////////////////
			// Find minimum and maximum projections of each vertex on the axis

			static void ProjectOnAxis(const glm::vec2 &p0, const glm::vec2 &p1, const glm::vec2 &p2, const glm::vec2 &p3,
								 	  const glm::vec2& axis, float &minx, float &maxx)
			{

				float dist = p0.x * axis.x + p0.y * axis.y;

				minx = dist;
				maxx = dist;

				dist = p1.x * axis.x + p1.y * axis.y;

				if (dist < minx) minx = dist;
				else if (dist > maxx) maxx = dist;

				dist = p2.x * axis.x + p2.y * axis.y;

				if (dist < minx) minx = dist;
				else if (dist > maxx) maxx = dist;

				dist = p3.x * axis.x + p3.y * axis.y;

				if (dist < minx) minx = dist;
				else if (dist > maxx) maxx = dist;

			}

			////////////////////////////////////////////////////////////////
			// Separating Axis Theorem (SAT) collision test
			// Minimum Translation Vector (MTV) is returned for the first Oriented Bounding Box (OBB)

			static bool AOBBOX2DSAT(const glm::vec2 &p0, const glm::vec2 &p1, const glm::vec2 &p2, const glm::vec2 &p3,
								    const glm::vec2 &c1, const glm::vec2 &up1, const glm::vec2 &right1,
								    const glm::vec2 &q0, const glm::vec2 &q1, const glm::vec2 &q2, const glm::vec2 &q3,
								    const glm::vec2 &c2, const glm::vec2 &up2, const glm::vec2 &right2,
								    glm::vec2& mtv)
			{

				// axes for which we'll test stuff. Two for each box, because testing for parallel axes isn't needed

				float minOverlap;
				float overlap;
				float minA, maxA;
				float minB, maxB;
				float maxx, minx;

				minOverlap =  FLT_MAX;
				minA       =  FLT_MAX;
				maxA       = -FLT_MAX;
				minB       =  FLT_MAX;
				maxB       = -FLT_MAX;

				ProjectOnAxis(p0, p1, p2, p3, up1, minA, maxA);
				ProjectOnAxis(q0, q1, q2, q3, up1, minB, maxB);

				// overlap test

				if (minA > maxB || maxA < minB)
					return false;

				maxx = minA;
				minx = maxA;

				if (maxB < minx) minx = maxB;
				if (minB > maxx) maxx = minB;

				overlap = minx - maxx;

				// test for minimum

				if (overlap < minOverlap)
				{
					minOverlap = overlap;
					mtv = up1 * minOverlap;
				}

				ProjectOnAxis(p0, p1, p2, p3, right1, minA, maxA);
				ProjectOnAxis(q0, q1, q2, q3, right1, minB, maxB);

				// overlap test

				if (minA > maxB || maxA < minB)
					return false;

				maxx = minA;
				minx = maxA;

				if (maxB < minx) minx = maxB;
				if (minB > maxx) maxx = minB;

				overlap = minx - maxx;

				// test for minimum

				if (overlap < minOverlap)
				{
					minOverlap = overlap;
					mtv = right1 * minOverlap;
				}

				ProjectOnAxis(p0, p1, p2, p3, up2, minA, maxA);
				ProjectOnAxis(q0, q1, q2, q3, up2, minB, maxB);

				// overlap test

				if (minA > maxB || maxA < minB)
					return false;

				maxx = minA;
				minx = maxA;

				if (maxB < minx) minx = maxB;
				if (minB > maxx) maxx = minB;

				overlap = minx - maxx;

				// test for minimum

				if (overlap < minOverlap)
				{
					minOverlap = overlap;
					mtv = up2 * minOverlap;
				}

				ProjectOnAxis(p0, p1, p2, p3, right2, minA, maxA);
				ProjectOnAxis(q0, q1, q2, q3, right2, minB, maxB);

				// overlap test

				if (minA > maxB || maxA < minB)
					return false;

				maxx = minA;
				minx = maxA;

				if (maxB < minx) minx = maxB;
				if (minB > maxx) maxx = minB;

				overlap = minx - maxx;

				// test for minimum

				if (overlap < minOverlap)
				{
					minOverlap = overlap;
					mtv = right2 * minOverlap;
				}

				// need to reverse MTV if center offset and overlap are not pointing in the same direction

				if ( ( c1.x - c2.x ) * mtv.x + ( c1.y - c2.y ) * mtv.y < 0) mtv = -mtv;

				return true;
			}

			////////////////////////////////////////////////////////////////////////////
			// axis aligned / oriented bounding box collision test
			
			static int AOBBoxVsAOBBoxTest(const glm::vec2 &boxa0, const glm::vec2 &boxa1, const glm::vec2 &boxa2, const glm::vec2 &boxa3,
										  const glm::vec2 &boxb0, const glm::vec2 &boxb1, const glm::vec2 &boxb2, const glm::vec2 &boxb3,
				                          glm::vec2 &mtv,
										  float eps = vml::math::EPSILON)
			{
				glm::vec2 va1 = glm::normalize(boxa1 - boxa0);
				glm::vec2 va2 = glm::normalize(boxa2 - boxa1);
				glm::vec2 va3 = glm::normalize(boxa3 - boxa2);
				glm::vec2 va4 = glm::normalize(boxa0 - boxa3);

				glm::vec2 c1  = (boxa0 + boxa1 + boxa2 + boxa3 ) * 0.25f;

				glm::vec2 vb1 = glm::normalize(boxb1 - boxb0);
				glm::vec2 vb2 = glm::normalize(boxb2 - boxb1);
				glm::vec2 vb3 = glm::normalize(boxb3 - boxb2);
				glm::vec2 vb4 = glm::normalize(boxb0 - boxb3);

				glm::vec2 c2 = (boxb0 + boxb1 + boxb2 + boxb3) * 0.25f;

				if (vml::geo2d::IsBoundingBoxInsideBoundingBox(boxb0, boxb1, boxb2, boxb3,
															   vb1, vb2, vb3, vb4,
															   boxa0, boxa1, boxa2, boxa3,eps))
				{
					return vml::geo2d::AOBBOX_FIRST_INSIDE_SECOND;
				}

				if (vml::geo2d::IsBoundingBoxInsideBoundingBox(boxa0, boxa1, boxa2, boxa3,
															   va1, va2, va3, va4,
															   boxb0, boxb1, boxb2, boxb3,eps))
				{
					return vml::geo2d::AOBBOX_SECOND_INSIDE_FIRST;
				}

				if ( AOBBOX2DSAT( boxa0, boxa1, boxa2, boxa3, c1, va1, va2,
								  boxb0, boxb1, boxb2, boxb3, c2, vb1, vb2,mtv) )
					{
						return vml::geo2d::AOBBOX_INTERSECTED;
					}

				return vml::geo2d::AOBBOX_DISJOINT;
			}

	} // end of geo2d namespace

} // end of vml namepsace

 ///////////////////////////////////////////////////////////////////////////////////////
 // 2d triangles

namespace vml
{
	namespace geo2d
	{
				/////////////////////////////////////////////////
				// test inclusion between point and
				// sphere

				static const bool IsPointInCircle(const glm::vec2 &p, const glm::vec2 &c, const float radius)
				{
					glm::vec2 r = p - c;
					return (r.x*r.x + r.y*r.y <= radius * radius);
				}

				/////////////////////////////////////////////////////////////////////////////////////////////////////////////
				// test if a point is inside a triangle

				static bool IsPointInTriangle(const glm::vec2 &p, 
					                          const glm::vec2 &v1, 
											  const glm::vec2 &v2, 
											  const glm::vec2 &v3)
				{
				  if ( (p.x - v2.x) * (v1.y - v2.y) - (v1.x - v2.x) * (p.y - v2.y) >=0.0f )
				  if ( (p.x - v3.x) * (v2.y - v3.y) - (v2.x - v3.x) * (p.y - v3.y) >=0.0f )
				  if ( (p.x - v1.x) * (v3.y - v1.y) - (v3.x - v1.x) * (p.y - v1.y) >=0.0f )
				   return true;
				  return false;
				}

				/////////////////////////////////////////////////////////////////////////////////////////////////////////////
				// area of a triangle

				static float TriangleArea( const glm::vec2 &a, const glm::vec2 &b, const glm::vec2 &c )
				{
					return fabs( (c.y-a.y)*(b.x-a.x)-(b.y-a.y)*(c.x-a.x) ) *0.5f;
				}

				/////////////////////////////////////////////////////////////////////////////////////////////////////////////
				// computes triangle centroid

				static glm::vec2 TriangleCentroid( const glm::vec2 &a, const glm::vec2 &b, const glm::vec2 &c )
				{
					return glm::vec2( (a.x+b.x+c.x)*0.33333f , (a.y+b.y+c.y)*0.33333f ); 
				}
	
				/////////////////////////////////////////////////////////////////////////////////////////////////////////////
				// computes if triangle is ccw

				static bool IsTtriangleCCW(const glm::vec2 &a, const glm::vec2 &b, const glm::vec2 &c)
				{
					return (c.y - a.y)*(b.x - a.x) > (b.y - a.y)*(c.x - a.x);
				}


	} // end of geo2d namespace

} // end of vml namepsace

  ///////////////////////////////////////////////////////////////////////////////////////
  // 2d points generation functions

namespace vml
{
	namespace geo2d
	{

				/////////////////////////////////////////////////////////////////////////
				// generate random points inside a circle, given center and radius
				// mode accepts two values :
				// 0 points are more concentrated towards the center
				// 1 points are more uniformly distribuited 

				static std::vector<glm::vec2> GenerateRandomPointsInsideCircle( const glm::vec2 &center,
																				const float radius,
																				size_t n,
																				unsigned int mode )
				{
					std::vector< glm::vec2 > points;
					float angle, dist;

					if (mode == 0)
					{
						for (size_t i = 0; i < n; ++i)
						{
							angle = ((float)rand() / (RAND_MAX + 1.0f))*vml::math::PIMUL2;
							dist  = ((float)rand() / (RAND_MAX + 1.0f))*radius;
							points.emplace_back(glm::vec2(cos(angle)*dist + center.x, sin(angle)*dist + center.y));
						}
					}
					else if (mode == 1)
					{
						for (size_t i = 0; i < n; ++i)
						{
							angle = ((float)rand() / (RAND_MAX + 1.0f))*vml::math::PIMUL2;
							dist  = sqrtf((float)rand() / (RAND_MAX + 1.0f))*radius;
							points.emplace_back(glm::vec2(cos(angle)*dist + center.x, sin(angle)*dist + center.y));
						}
					}
					return points;
				}

		} // end of geo2d

} // end of namespace


	/*

		/////////////////////////////////////////////////////////////////////
		// cartesian to polar

		template < class T >
		void CartesianToPolar( const CVec2<T> p, T *radius, T* angle )
		{
			if ( point[0]==0.0f ) point[0]=__EPSILON;
			*radius=sqrtf( point[0]*point[0]+point[1]*point[1] );
			*angle=atan( point[1]/point[0] );
		}

		/////////////////////////////////////////////////////////////////////
		// polar to cartesian

		template < class T >
		void PolarToCartesian( const T radius, const T angle, T *x, T* y )
		{
			*x=radius*cos( angle );
			*y=radius*sin( angle );
		}

	};

}
*/

/*
//  Purpose:
//   TRIANGLE_INCIRCLE_2D computes the inscribed circle of a triangle in 2D.
//  Discussion:
//   The inscribed circle of a triangle is the largest circle that can
//    be drawn inside the triangle.  It is tangent to all three sides,
//    and the lines from its center to the vertices bisect the angles
//   made by each vertex.
//  Parameters:
//    Input, float X1, Y1, X2, Y2, X3, Y3, the X and Y coordinates
//    of the corners of the triangle.
//    Output, float *XC, *YC, *R, the coordinates of the center of the
//    inscribed circle, and its radius.

void triangle_incircle_2d ( float x1, float y1, float x2, float y2, 
  float x3, float y3, float *xc, float *yc, float *r )

{
  float perim;
  float s12;
  float s23;
  float s31;

  s12 = enorm0_2d ( x1, y1, x2, y2 );
  s23 = enorm0_2d ( x2, y2, x3, y3 );
  s31 = enorm0_2d ( x3, y3, x1, y1 );
  perim = s12 + s23 + s31;

  *xc = ( s23 * x1 + s31 * x2 + s12 * x3 ) / perim;
  *yc = ( s23 * y1 + s31 * y2 + s12 * y3 ) / perim;

  *r = 0.5 * sqrt (
      ( - s12 + s23 + s31 )
    * ( + s12 - s23 + s31 )
    * ( + s12 + s23 - s31 ) / perim );

  return;
}
*/

/*

	////////////////////////////////////////////////////////////////////
	// Return the clockwise status of a curve, clockwise or counterclockwise
	// n vertices making up curve p
	//   return 0 for incomputables eg: colinear points
	//          CLOCKWISE == 1
	//          COUNfloatERCLOCKWISE == 2
	//   It is assumed that
	//   - the last point is * not * coincident with 
	//	   the first the polygon is closed at time of 
	//     construction, adding a last vertex
	//	   may cause unwanted results
	//   - the last point is not repeated.
	//   - the polygon is simple (does not intersect itself or have holes)
	// assumes points are ordered in an array in strided coordinates
	// example p[0]=x1, p[1]=y1 , p[2]=x2, p[3]=y2

	static int floatestClockWise( float *p,int n)
	{
	   if (n < 3)
		  return(0);

		int i,j,k;
		int count;
		float ux,uy;
		float vx,vy;
		float d;

		count=0;

		for ( i= 0; i<n; i++ )
		 {

			j=(i+1) % n;
			k=(i+2) % n;
	
			ux=p[ i*2   ]-p[ j*2   ];
			uy=p[ i*2+1 ]-p[ j*2+1 ];
	
			vx=p[ k*2   ]-p[ j*2   ];
			vy=p[ k*2+1 ]-p[ j*2+1 ];
	
			d=ux*vy-vx*uy;

			if (d < 0)
				count--;
			else if (d > 0)
			 count++;
		 }

		 if (count > 0)
		  return(2);		// counterclockwise
		 else if (count < 0)
		  return(1);		// clockwise
 		
		return 0;
	}

//////////////////////////////////////////////////////////

int _XMIN , _YMIN , _XMAX , _YMAX;

void SetClipWindow( int x1 , int y1 , int x2 , int y2 )
{
    _XMIN = x1; _XMAX = x2;
    _YMIN = y1; _YMAX = y2;
}

void linedraw ( CDC * pDC , int x1 , int y1 , int x2 , int y2 , COLORREF rgb )
{   int d , x , y , ax , ay , sx , sy , dx , dy;
    dx = x2 - x1;  ax = abs( dx ) << 1;
    if ( dx > 0 ) sx = 1;    if ( dx < 0 ) sx = - 1;    if ( dx == 0 ) sx = 0;
    dy = y2 - y1;  ay = abs( dy ) << 1;
    if ( dy > 0 ) sy = 1;    if ( dy < 0 ) sy = - 1;    if ( dy == 0 ) sy = 0;
    x = x1;
    y = y1;
    if ( ax > ay )
    {
            d = ay - ( ax >> 1 );
        for ( ;; )
        {

                pDC -> SetPixel( x , y , rgb );

            if ( x == x2 ) return;
            if ( d >= 0 )
            {
                    y += sy;
                d -= ax;
            }
            x += sx;
            d += ay;
        }
    }
    else
    {
            d = ax - ( ay >> 1 );
        for ( ;; )
        {
                pDC -> SetPixel( x , y , rgb );
            if ( y == y2 ) return;
            if ( d >= 0 )
            {
                    x += sx;
                d -= ay;
            }
            y += sy;
            d += ax;
        }
    }


}


void barycent(float x0, float y0, float x1, float y1,
float x2, float y2, 
    float vx, float vy,
    float *u, float *v, float *w)
{
    // compute the area of the big triangle
    float totalarea = triarea(x0, y0, x1, y1, x2, y2);

    // divide the area of each small triangle by the area of the big triangle
    *u = triarea(x1, y1, vx, vy, x2, y2)/totalarea;
    *v = triarea(x0, y0, vx, vy, x2, y2)/totalarea;
    *w = triarea(x0, y0, vx, vy, x1, y1)/totalarea;   
  
}

*/

static float angleRepeat(float a)
{
	return std::fmod(std::fmod(a, TWO_PI) + TWO_PI, TWO_PI);
}

float fm_sphereVolume(float radius) // return's the volume of a sphere of this radius (4/3 PI * R cubed )
{
	return (4.0f / 3.0f) * FM_PI * radius * radius * radius;
}


float fm_cylinderVolume(float radius, float h)
{
	return FM_PI * radius * radius *h;
}

float fm_capsuleVolume(float radius, float h)
{
	float volume = fm_sphereVolume(radius); // volume of the sphere portion.
	float ch = h - radius * 2; // this is the cylinder length
	if (ch > 0)
	{
		volume += fm_cylinderVolume(radius, ch);
	}
	return volume;
}


float fm_dot(const float *p1, const float *p2)
{
	return p1[0] * p2[0] + p1[1] * p2[1] + p1[2] * p2[2];
}

void fm_cross(float *cross, const float *a, const float *b)
{
	cross[0] = a[1] * b[2] - a[2] * b[1];
	cross[1] = a[2] * b[0] - a[0] * b[2];
	cross[2] = a[0] * b[1] - a[1] * b[0];
}

void fm_computeNormalVector(float *n, const float *p1, const float *p2)
{
	n[0] = p2[0] - p1[0];
	n[1] = p2[1] - p1[1];
	n[2] = p2[2] - p1[2];
	fm_normalize(n);
}

bool  fm_computeWindingOrder(const float *p1, const float *p2, const float *p3) // returns true if the triangle is clockwise.
{
	bool ret = false;

	float v1[3];
	float v2[3];

	fm_computeNormalVector(v1, p1, p2); // p2-p1 (as vector) and then normalized
	fm_computeNormalVector(v2, p1, p3); // p3-p1 (as vector) and then normalized

	float cross[3];

	fm_cross(cross, v1, v2);
	float ref[3] = { 1, 0, 0 };

	float d = fm_dot(cross, ref);


	if (d <= 0)
		ret = false;
	else
		ret = true;

	return ret;
}

float fm_normalize(float *n) // normalize this vector
{

	float dist = n[0] * n[0] + n[1] * n[1] + n[2] * n[2];
	float mag = 0;

	if (dist > 0.0000001f)
		mag = 1.0f / sqrtf(dist);

	n[0] *= mag;
	n[1] *= mag;
	n[2] *= mag;

	return mag;
}

std::vector<glm::vec2> Linear(glm::vec2 &a, glm::vec2 &b , const size_t n )
{
	std::vector<glm::vec2> v;
	v.resize(n+1);
	glm::vec2 d = b - a;
	float s = 1.0f / (double)(n);
	size_t i = 0;
	for (float j = 0.0f; j <=1.0f; j += s)
		v[i++] = a + j*d;
	return v;
}

std::string ToString(const std::vector<glm::vec2> &v)
{
	std::stringstream ss;
	if (v.size() == 0) return "";
	for (size_t i = 0; i < v.size(); i++)
		ss << i << " : ( " << v[i].x << " , " << v[i].y <<" )\n";
	ss << std::endl;
	return ss.str();
}

/////////////////////////////////////////////////////////////////////////////

// Limits angle between -PI & PI using modulus arithmetic
template <typename Scalar>
inline Scalar LimitPi(Scalar theta)
{
	return Mod2Pi(theta + M_PI) - M_PI;
}

// Limits angle between zero & 2 PI using modulus arithmetic
template <typename Scalar>
inline Scalar Mod2Pi(Scalar theta)
{
	return theta - 2 * M_PI * floor(theta / (2 * M_PI));
}

inline bool IsPOT(int i)
{
	assert(i > 0);
	float t = log(float(i)) * vml::math::INVLN2;
	return (t - floor(t)) == 0.0f;
}

inline int GetGreaterPOT(int i)
{
	assert(i > 0);
	int p = int(log(float(i)) * vml::math::INVLN2);
	return 2 << p;
}


////////////////////////////////////////////////////////////////////////////

std::vector<glm::vec2> Linear(glm::vec2 &a, glm::vec2 &b, const size_t n)
{
	std::vector<glm::vec2> v;
	v.resize(n + 1);
	glm::vec2 d = b - a;
	float s = 1.0f / (double)(n);
	size_t i = 0;
	for (float j = 0.0f; j <= 1.0f; j += s)
		v[i++] = a + j * d;
	return v;
}

std::string ToString(const std::vector<glm::vec2> &v)
{
	std::stringstream ss;
	if (v.size() == 0) return "";
	for (size_t i = 0; i < v.size(); i++)
		ss << i << " : ( " << v[i].x << " , " << v[i].y << " )\n";
	ss << std::endl;
	return ss.str();
}

////////////////////////////////////////////////////////////////////////////

std::vector<glm::vec2> Linear(glm::vec2 &a, glm::vec2 &b, const size_t n)
{
	std::vector<glm::vec2> v;
	v.resize(n + 1);
	glm::vec2 d = b - a;
	float s = 1.0f / (double)(n);
	size_t i = 0;
	for (float j = 0.0f; j <= 1.0f; j += s)
		v[i++] = a + j * d;
	return v;
}

std::string ToString(const std::vector<glm::vec2> &v)
{
	std::stringstream ss;
	if (v.size() == 0) return "";
	for (size_t i = 0; i < v.size(); i++)
		ss << i << " : ( " << v[i].x << " , " << v[i].y << " )\n";
	ss << std::endl;
	return ss.str();
}

///////////////////////////////////////////////////////////////////////////////

/*
inline float ConvertHalfPiSin(const float fAngle, bool& bNeg)
{
	int nb = static_cast<int>(fAngle*FastMath::INV_PI_f);
	float fA = fAngle-nb*FastMath::PI_f;
	bNeg = (fA < 0.0f);
	if (bNeg)
	fA = -fA;
	if (nb & 1)//impair
	bNeg = !bNeg;
	return (fA > FastMath::HALF_PI_f) ? (FastMath::PI_f - fA) : fA;
}

inline double ConvertHalfPiSin(const double fAngle, bool& bNeg)
{
	int nb = static_cast<int>(fAngle*FastMath::INV_PI_d);
	double fA = fAngle-nb*FastMath::PI_d;
	bNeg = (fA < 0.0);
	if (bNeg)
	fA = -fA;
	if (nb & 1)//impair
	bNeg = !bNeg;
	return (fA > FastMath::HALF_PI_d) ? (FastMath::PI_d - fA) : fA;
}

inline float ConvertHalfPiCos(const float fAngle, bool& bNeg)
{
	float fA = fAngle - (static_cast<int>(fAngle*FastMath::INV_TWO_PI_f) * FastMath::TWO_PI_f);
	if (fA < 0.0f)
	fA = -fA;
	if (fA > FastMath::PI_d)
	fA = FastMath::TWO_PI_f-fA;
	return (bNeg = (fA > FastMath::HALF_PI_f)) ? (FastMath::PI_f - fA) : fA;
}

inline double ConvertHalfPiCos(const double fAngle, bool& bNeg)
{
	double fA = fAngle - (static_cast<int>(fAngle*FastMath::INV_TWO_PI_d) * FastMath::TWO_PI_d);
	if (fA < 0.0)
	fA = -fA;
	if (fA > FastMath::PI_d)
	fA = FastMath::TWO_PI_d-fA;
	return (bNeg = (fA > FastMath::HALF_PI_d)) ? (FastMath::PI_d - fA) : fA;
}

// 1/sqrt()
inline float fastInvSqrt(float fX)
{
	#ifdef NFASTMATH
	return 1.f/sqrtf(fX);
	#else
	float fHalf = 0.5f * fX;
	int i = *reinterpret_cast<int*>(&fX);
	i = 0x5f3759df - (i >> 1); // This line hides a LOT of math!
	fX = *reinterpret_cast<float*>(&i);
	// repeat this statement for a better approximation
	fX = fX*(1.5f - fHalf*fX*fX);
	fX = fX*(1.5f - fHalf*fX*fX);
	return fX;
	#endif
}

inline double fastInvSqrt(double fX)
{
	#ifdef NFASTMATH
	return 1./sqrt(fX);
	#else
	double fHalf = 0.5 * fX;
	float fXf = static_cast<float>(fX);
	int i = *reinterpret_cast<int*>(&fXf);
	i = 0x5f3759df - (i >> 1); // This line hides a LOT of math!
	fX = *reinterpret_cast<float*>(&i);
	// repeat this statement for a better approximation
	fX = fX*(1.5 - fHalf*fX*fX);
	fX = fX*(1.5 - fHalf*fX*fX);
	return fX;
	#endif
}

//sqrt(fX)
inline float fastSqrt(float fX)
{
	#ifdef NFASTMATH
	return sqrtf(fX);
	#else
	float tmp = fX;
	float fHalf = 0.5f*fX;
	int i = *reinterpret_cast<int*>(&fX);
	i = 0x5f3759df - (i >> 1); // This line hides a LOT of math!
	fX = *reinterpret_cast<float*>(&i);
	// repeat this statement for a better approximation
	fX = fX*(1.5f - fHalf*fX*fX);
	fX = fX*(1.5f - fHalf*fX*fX);
	return tmp * fX;
	#endif
}

inline double fastSqrt(double fX)
{
	#ifdef NFASTMATH
	return sqrt(fX);
	#else
	double tmp = fX;
	double fHalf = 0.5*fX;
	float  fXf = static_cast<float>(fX);
	int i = *reinterpret_cast<int*>(&fXf);
	i = 0x5f3759df - (i >> 1); // This line hides a LOT of math!
	fX = *reinterpret_cast<float*>(&i);
	// repeat this statement for a better approximation
	fX = fX*(1.5 - fHalf*fX*fX);
	fX = fX*(1.5 - fHalf*fX*fX);
	return tmp * fX;
	#endif
}

//sin(fAngle)
inline float fastSin(float fAngle)
{
	#ifdef NFASTMATH
		return sin(fAngle);
	#else
		bool bNeg      = false;
		float fA       = ((fAngle>FastMath::HALF_PI_f) || (fAngle<0.0f)) ? FastMath::ConvertHalfPiSin(fAngle,bNeg):fAngle;
		float fASqr    = fA*fA;
		float fResult  = 7.61e-03f;
		fResult       *= fASqr;
		fResult       -= 1.6605e-01f;
		fResult       *= fASqr;
		fResult       += 1.0f;
		fResult       *= fA;
		return bNeg ? -fResult : fResult;
	#endif
}

inline double fastSin(double fAngle)
{
	#ifdef NFASTMATH
		return sin(fAngle);
	#else
		bool bNeg       = false;
		double fA       = ((fAngle>FastMath::HALF_PI_d) || (fAngle<0.0f)) ? FastMath::ConvertHalfPiSin(fAngle,bNeg):fAngle;
		double fASqr    = fA*fA;
		double fResult  = 7.61e-03;
		fResult        *= fASqr;
		fResult        -= 1.6605e-01;
		fResult        *= fASqr;
		fResult        += 1.0;
		fResult        *= fA;
		return bNeg ? -fResult : fResult;
	#endif
}

//cos(fAngle)
inline float fastCos(float fAngle)
{
	#ifdef NFASTMATH
		return cosf(fAngle);
	#else
		bool bNeg      = false;
		float fA       = ((fAngle>FastMath::HALF_PI_f) || (fAngle<0.0f)) ? FastMath::ConvertHalfPiCos(fAngle,bNeg):fAngle;
		float fASqr    = fA*fA;
		float fResult  = 3.705e-02f;
		fResult       *= fASqr;
		fResult       -= 4.967e-01f;
		fResult       *= fASqr;
		fResult       += 1.0f;
		return bNeg ? -fResult : fResult;
	#endif
}

inline double fastCos(double fAngle)
{
	#ifdef NFASTMATH
		return cos(fAngle);
	#else
		bool bNeg       = false;
		double fA       = ((fAngle>FastMath::HALF_PI_d) || (fAngle<0.0f)) ? FastMath::ConvertHalfPiCos(fAngle,bNeg):fAngle;
		double fASqr    = fA*fA;
		double fResult  = 3.705e-02;
		fResult        *= fASqr;
		fResult        -= 4.967e-01;
		fResult        *= fASqr;
		fResult        += 1.0;
		return bNeg ? -fResult : fResult;
	#endif
}

//tan(fAngle)
inline float fastTan(float fAngle)
{
	#ifdef NFASTMATH
		return tanf(fAngle);
	#else
		if ( (fAngle>FastMath::QUARTER_PI_f) || (fAngle<0.0f) )
			return FastMath::fastSin(fAngle)/FastMath::fastCos(fAngle);
		float fA       = fAngle;
		float fASqr    = fA*fA;
		float fResult  = 2.033e-01f;
		fResult       *= fASqr;
		fResult       += 3.1755e-01f;
		fResult       *= fASqr;
		fResult       += 1.0f;
		fResult       *= fA;
		return fResult;
	#endif
}

inline double fastTan(double fAngle)
{
	#ifdef NFASTMATH
		return tan(fAngle);
	#else
		if ( (fAngle>FastMath::QUARTER_PI_d) || (fAngle<0.0) )
			return FastMath::fastSin(fAngle)/FastMath::fastCos(fAngle);
		double fA       = fAngle;
		double fASqr    = fA*fA;
		double fResult  = 2.033e-01;
		fResult        *= fASqr;
		fResult        += 3.1755e-01;
		fResult        *= fASqr;
		fResult        += 1.0;
		fResult        *= fA;
		return fResult;
	#endif
}

//asin(fValue)
inline float fastASin(float fValue)
{
	#ifdef NFASTMATH
		return asinf(fValue);
	#else
		float fV      = (fValue<0.0f) ? -fValue : fValue;
		float fRoot   = FastMath::fastSqrt(1.0f - fV);
		float fResult = -0.0187293f;
		fResult *= fV;
		fResult += 0.0742610f;
		fResult *= fV;
		fResult -= 0.2121144f;
		fResult *= fV;
		//fResult += 1.5707288f;
		fResult += FastMath::HALF_PI_f;
		fResult  = FastMath::HALF_PI_f - fRoot*fResult;
		return (fValue<0.0f) ? -fResult : fResult;
	#endif
}

inline double fastASin(double fValue)
{
	#ifdef NFASTMATH
		return asin(fValue);
	#else
		double fV      = (fValue<0.0) ? -fValue : fValue;
		double fRoot   = FastMath::fastSqrt(1.0 - fV);
		double fResult = -0.0187293;
		fResult *= fV;
		fResult += 0.0742610;
		fResult *= fV;
		fResult -= 0.2121144;
		fResult *= fV;
		//fResult += 1.5707288;
		fResult += FastMath::HALF_PI_d;
		fResult  = FastMath::HALF_PI_d - fRoot*fResult;
		return (fValue<0.0) ? -fResult : fResult;
	#endif
}

//acos(fValue)
inline float fastACos(float fValue)
{
	#ifdef NFASTMATH
		return acosf(fValue);
	#else
		float fV      = (fValue<0.0f) ? -fValue : fValue;
		float fRoot   = FastMath::fastSqrt((1.0f)-fV);
		float fResult = -0.0187293f;
		fResult *= fV;
		fResult += 0.0742610f;
		fResult *= fV;
		fResult -= 0.2121144f;
		fResult *= fV;
		//fResult += 1.5707288f;
		fResult += FastMath::HALF_PI_f;
		fResult *= fRoot;
		return (fValue<0.0f) ? PI_f-fResult : fResult;
	#endif
}

inline double fastACos(double fValue)
{
	#ifdef NFASTMATH
		return acos(fValue);
	#else
		double fV      = (fValue<0.0) ? -fValue : fValue;
		double fRoot   = FastMath::fastSqrt((1.0)-fV);
		double fResult = -0.0187293;
		fResult *= fV;
		fResult += 0.0742610;
		fResult *= fV;
		fResult -= 0.2121144;
		fResult *= fV;
		//fResult += 1.5707288;
		fResult += FastMath::HALF_PI_d;
		fResult *= fRoot;
		return (fValue<0.0) ? PI_d-fResult : fResult;
	#endif
}

//atan(fValue)
inline float fastATan(float fValue)
{
	#ifdef NFASTMATH
		return atanf(fValue);
	#else
		if (fValue == 0.0f) return 0.0f;
		float fV       = ( (fValue>1.0f) || (fValue<-1.0f) ) ? 1.0f/fValue : fValue;
		float fVSqr    = fV*fV;
		float fResult  = 0.0208351f;
		fResult       *= fVSqr;
		fResult       -= 0.085133f;
		fResult       *= fVSqr;
		fResult       += 0.180141f;
		fResult       *= fVSqr;
		fResult       -= 0.3302995f;
		fResult       *= fVSqr;
		fResult       += 0.999866f;
		fResult       *= fV;
		return (fValue>1.0f) ? (FastMath::HALF_PI_f - fResult):(fValue<-1.0f) ? -(fResult + FastMath::HALF_PI_f):fResult;
	#endif
}

inline double fastATan(double fValue)
{
	#ifdef NFASTMATH
		return atan(fValue);
	#else
		if (fValue == 0.0) return 0.0;
		double fV       = ( (fValue>1.0) || (fValue<-1.0) ) ? 1.0/fValue : fValue;
		double fVSqr    = fV*fV;
		double fResult  = 0.0208351;
		fResult        *= fVSqr;
		fResult        -= 0.085133;
		fResult        *= fVSqr;
		fResult        += 0.180141;
		fResult        *= fVSqr;
		fResult        -= 0.3302995;
		fResult        *= fVSqr;
		fResult        += 0.999866;
		fResult        *= fV;
		return (fValue>1.0) ? (FastMath::HALF_PI_d-fResult):(fValue<-1.0) ? -(fResult+FastMath::HALF_PI_d): fResult;
	#endif
}

inline float fastExp(float x)
{
	#ifdef NFASTMATH
		return expf(x);
	#else
		//il faut que sizeof(int) = sizeof(double)/2 = 4
		union
		{
			int i[2];
			double d;
		} n;
		n.d = 0;
		if (!is_little_endian())
			n.i[0] = static_cast<int>((1048576.0f/FastMath::M_LN2_f)*x+(1072693248.0f - 60801.0f));
		else
			n.i[1] = static_cast<int>((1048576.0f/FastMath::M_LN2_f)*x+(1072693248.0f - 60801.0f));
		return n.d;
	#endif
}

inline double fastExp(double x)
{
	#ifdef NFASTMATH
		return exp(x);
	#else
		//il faut que sizeof(int) = sizeof(double)/2 = 4
		assert(sizeof(int) == 4);
		assert(sizeof(int) == sizeof(double)/2);
		union
		{
			int i[2];
			double d;
		} n;
		n.d = 0;
		if (!is_little_endian())
			n.i[0] = static_cast<int>((1048576.0/FastMath::M_LN2_d)*x+(1072693248.0 - 60801.0));
		else
			n.i[1] = static_cast<int>((1048576.0/FastMath::M_LN2_d)*x+(1072693248.0 - 60801.0));
		return n.d;
	#endif
}

inline float fastCosh(float x)
{
	#ifdef NFASTMATH
		return coshf(x);
	#else
		return (fastExp(x)+fastExp(-x))/2.0f;
	#endif
}

inline double fastCosh(double x)
{
	#ifdef NFASTMATH
		return cosh(x);
	#else
		return (fastExp(x)+fastExp(-x))/2.0;
	#endif
}

inline float fastSinh(float x)
{
	#ifdef NFASTMATH
		return sinhf(x);
	#else
		return (fastExp(x)+fastExp(-x))/2.0f;
	#endif
}

inline double fastSinh(double x)
{
	#ifdef NFASTMATH
		return sinh(x);
	#else
		return (fastExp(x)-fastExp(-x))/2.0;
	#endif
}

inline float fastTanh(float x)
{
	#ifdef NFASTMATH
		return tanhf(x);
	#else
		const float ex = fastExp(x);
		const float emx = fastExp(-x);
		return (ex-emx)/(ex+emx);
	#endif
}

inline double fastTanh(double x)
{
	#ifdef NFASTMATH
		return tanh(x);
	#else
		const double ex = fastExp(x);
		const double emx = fastExp(-x);
		return (ex-emx)/(ex+emx);
	#endif
}
*/


typedef std::int8_t   i8;
typedef std::int16_t  i16;
typedef std::int32_t  i32;
typedef std::int64_t  i64;

typedef std::uint8_t  u8;
typedef std::uint16_t u16;
typedef std::uint32_t u32;
typedef std::uint64_t u64;

typedef std::uint32_t b32;

typedef float  r32;
typedef double r64;


#define SID(string) custom_simple_hash(string)

inline unsigned int custom_simple_hash(const std::string &str)
{
	unsigned int hash = 0;

	for (auto& it : str) {
		// NOTE(Joey): be sure to use prime numbers
		hash = 37 * hash + 17 * static_cast<char>(it);
	}

	// NOTE(Joey): hash value will automatically wrap around 
	return hash;
}
// NOTE(Joey): supports c string literals
inline unsigned int custom_simple_hash(const char* cStr)
{
	std::string str(cStr);
	return custom_simple_hash(str);
}
namespace floating_point
{

	/* NOTE(Joey):

	  When comparing two floating point values one can use
	  an epsilon value to mitigate the precision issues of
	  a floating point. However, this is an absolute value
	  while the magnitude of error on floating point values
	  is not absolute (the error of precision increases as
	  the magnitude of the value increases).

	  We thus compare two floating points within a given
	  'relative' interval instead of an 'absolute' fixed
	  interval epsilon.

	  We can compute the relative interval by dividing the
	  difference of a and b by b and see if the absolute
	  value is less than or equal to epsilon. We can remove
	  the division by multiplying the epsilon by b.

	  For a more detailled description: see 1.4.7 in
	  'Essential mathematics for Games and Interactive
	  Applications'.

	*/

	// NOTE(Nabil/htmlboss): The STL has an overloaded abs()
	inline bool compare(const float a, const float b, const float epsilon)
	{
		const float diff = std::abs(a - b);
		// NOTE(Joey): originally we want to take the absolute max of either
		// a or b or 1.0 (s.t. we don't scale epsilon down) to make sure we 
		// scale epsilon by the biggest value; however, max() can be 
		// expensive so we approximate by adding all 3 values together.
		const float compare = epsilon * (std::abs(a) + std::abs(b) + 1.0f);
		return diff <= compare;
	}

	// NOTE(Joey): the above comparrison is more general, but can still be too
	// slow in performance critical code. Here we use a more efficient absolute
	// epsilon check which is fine if one takes the relative magnitude of the
	// inputs into account.
	inline bool compareAbsolute(const float a, const float b, const float epsilon)
	{
		return std::abs(a - b) <= epsilon;
	}
} // namespace floating_point

std::string IntToBitString(int i)
{
	std::string s;
	for (unsigned int mask = 0x80000000; mask; mask >>= 1)
		s += (i & mask) ? "1" : "0";
	return s;
}

template< class T>
bool IsSortedStl(const T& v)
{
	return std::is_sorted(v.begin(), v.end());
}

template <class T>
const bool CanCast(const std::string& from)
{
	std::istringstream i(from);
	T temp;
	return ((i >> temp) ? true : false);
}

int _tmain(int argc, _TCHAR* argv[])
{

	std::cout << IntToBitString(-128) << std::endl;

	std::getchar();

	return 0;
}




class Math
{
public:
	static const float PI;
	static const float HALF_PI;
	static const float QUARTER_PI;
	static const float TWO_PI;
	static const float EPSILON;

	template <typename T>
	static T bilerp(const T &a, const T &b, const T &c, const T &d, float u, float v)
	{
		// Performs a bilinear interpolation.
		//  P(u,v) = e + v(f - e)
		//  
		//  where
		//  e = a + u(b - a)
		//  f = c + u(d - c)
		//  u in range [0,1]
		//  v in range [0,1]

		return a * ((1.0f - u) * (1.0f - v))
			+ b * (u * (1.0f - v))
			+ c * (v * (1.0f - u))
			+ d * (u * v);
	}

	static void cartesianToSpherical(float x, float y, float z,
		float &rho, float &phi, float &theta)
	{
		// All angles are in radians.
		// rho = distance from origin O to point P (i.e., length of OP)
		// phi = angle between OP and the XZ plane
		// theta = angle between X-axis and OP projected onto XZ plane

		rho = sqrtf((x * x) + (y * y) + (z * z));
		phi = asinf(y / rho);
		theta = atan2f(z, x);
	}

	static bool closeEnough(float f1, float f2)
	{
		// Determines whether the two floating-point values f1 and f2 are
		// close enough together that they can be considered equal.

		return fabsf((f1 - f2) / ((f2 == 0.0f) ? 1.0f : f2)) < EPSILON;
	}

	static long floatToLong(float f)
	{
		// Converts a floating point number into an integer.
		// Fractional values are truncated as in ANSI C.
		// About 5 to 6 times faster than a standard typecast to an integer.

		long fpBits = *reinterpret_cast<const long*>(&f);
		long shift = 23 - (((fpBits & 0x7fffffff) >> 23) - 127);
		long result = ((fpBits & 0x7fffff) | (1 << 23)) >> shift;

		result = (result ^ (fpBits >> 31)) - (fpBits >> 31);
		result &= ~((((fpBits & 0x7fffffff) >> 23) - 127) >> 31);

		return result;
	}

	static bool isPower2(int x)
	{
		return ((x > 0) && ((x & (x - 1)) == 0));
	}


	static int nextMultipleOf(int multiple, int value)
	{
		// Returns the closest multiple of value that isn't less than value.

		return multiple * ((value + (multiple - 1)) / multiple);
	}
	
	static float random(float min, float max)
	{
		// Returns a random number in range [min,max].

		return min + (max - min) * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX));
	}

	static void sphericalToCartesian(float rho, float phi, float theta,
		float &x, float &y, float &z)
	{
		// All angles are in radians.
		// rho = distance from origin O to point P (i.e., length of OP)
		// phi = angle between OP and the XZ plane
		// theta = angle between X-axis and OP projected onto XZ plane

		x = rho * cosf(phi) * cosf(theta);
		y = rho * sinf(phi);
		z = rho * cosf(phi) * sinf(theta);
	}
};

// returns the screen-space (normalized device coordinates) bounds of a projected sphere
// center = view-space center of the sphere
// radius = world or view space radius of the sphere
// boxMin = bottom left of projected bounds
// boxMax = top right of projected bounds

bool ProjectedSphereAABB(vec3 center, float radius, inout vec3 boxMin, inout vec3 boxMax)
{
	/// sphere frustum culling 
	if (CullSphere(center, radius))
		return false;

	float d2 = dot(center, center);

	float a = sqrt(d2 - radius * radius);

	/// view-aligned "right" vector (right angle to the view plane from the center of the sphere. Since  "up" is always (0,n,0), replaced cross product with vec3(-c.z, 0, c.x)
	vec3 right = (radius / a) * vec3(-center.z, 0, center.x);
	vec3 up = vec3(0, radius, 0);

	vec4 projectedRight = Projection * vec4(right, 0);
	vec4 projectedUp = Projection * vec4(up, 0);

	vec4 projectedCenter = Projection * vec4(center, 1);

	vec4 north = projectedCenter + projectedUp;
	vec4 east = projectedCenter + projectedRight;
	vec4 south = projectedCenter - projectedUp;
	vec4 west = projectedCenter - projectedRight;

	north /= north.w;
	east /= east.w;
	west /= west.w;
	south /= south.w;

	boxMin = min(min(min(east, west), north), south).xyz;
	boxMax = max(max(max(east, west), north), south).xyz;


	return true;
}
/*
/////////////////////////////////////////////////////////////////////////////////////////

class CPolygon
{

		private:

			int		  m_n;					// Number of vertices
			C3Point  *m_point;				// array of C3Points defining vertices

		public:

			CPolygon();
			CPolygon(int);
			~CPolygon();

			BOOL    Closed();						// Is the polygon closed?
			int		GetSize() { return m_n; }		// Number of points
			BOOL	InSpan(int, int, int);			// is point in span of polygon?
			BOOL	InSpanProper(int, int, int);	// is point in span of polygon?
			BOOL	PointIn(C3Point P);				// Is point inside polygon?
			BOOL    SetSize(int);					// Change size of polygon
			void    RemoveAll() { SetSize(0); }		// Empty polygon of all points
			BOOL    Trim(int, int);					// Trim off ends of polygon
			BOOL    Close();						// Make polygon closed
			BOOL    Add(C3Point);					// Add point to polygon
			BOOL	SetAt(int nPos, C3Point& p);	// set point nPos as p
			void    Delete(int);					// Delete a vertex
			BOOL    InsertAt(int nPosition, C3Point P);	// insert point P at pos nPosition (0..m_n-1)
			void    FreeExtra();					// Free extra memory left over after deletes
			int		PointSeparation(int Point1, int Point2);	// Distance (in pts) between 2 points
			void    Rationalise(int);				// Combine colinear edges
			REAL    SegmentLength(int, int);			// Length of a segment of the polygon
			C3Point GetClosestPoint(C3Point p, int *nIndex = NULL);
			REAL    Area();							// returns polygon area
			C3Point Centroid();						// Calculate centroid of polygon
			BOOL	GetAttributes(REAL *pArea, C3Point *pCentroid, C3Point *pNorm,REAL *pSlope, REAL *pAspect);
			BOOL    Diagonal(int, int);				// Is edge a diagonal?
			virtual void Translate(VECTOR v);		// Translate polygon
			BOOL    Intersected(C3Point& p1, C3Point& p2);		// Does p1-p2 intersect polygon?
			BOOL    IntersectedProp(C3Point& p1, C3Point& p2);	// Does p1-p2 intersect polygon properly?
			BOOL Triangulate(CPolygon*);			// Triangulate: Ear clip
			BOOL CPTriangulate(CPolygon*, C3Point);	// Central point triangulation
			BOOL DelauneyTri(CPolygon*);			// Triangulate: Delauney
			BOOL LoadXY(LPCTSTR Filename, REAL Zdefault = D2Real(0.0));
			BOOL LoadXY(FILE* fp, REAL Zdefault = D2Real(0.0));
			BOOL LoadXYZ(LPCTSTR Filename, BOOL bWarn = TRUE);
			BOOL LoadXYZ(FILE* fp);
			BOOL Save(LPCTSTR Filename, BOOL bAsPoints = FALSE, BOOL bWarn = TRUE);
			void NaturalSpline(double*& b, double*& c, double*& d);
			REAL Curvature(int i);
			REAL Curvature(int nIndex, int nSampleSize);
			C3Point& operator[](int index);
			C3Point& Point(int index);
			void operator=(CPolygon& P);

	private:
			BOOL Diagonalie(int, int);
			BOOL InCone(int, int);
};

C3Point GetClosestPoint2D(C3Point& start, C3Point& end, C3Point& P);
REAL   Angle(C3Point, C3Point, C3Point);
REAL   Angle(VECTOR v, VECTOR u);
REAL   TriArea2(C3Point, C3Point, C3Point);
REAL   TriArea2(VECTOR u, VECTOR v);
BOOL   IntersectProp(C3Point, C3Point, C3Point, C3Point);
BOOL   Left(C3Point, C3Point, C3Point);
BOOL   LeftOn(C3Point, C3Point, C3Point);
BOOL   Colinear(C3Point, C3Point, C3Point);
BOOL   Between(C3Point, C3Point, C3Point);
BOOL   Intersect(C3Point, C3Point, C3Point, C3Point);
VECTOR Normal(C3Point p1, C3Point p2, C3Point p3);
VECTOR Scale(REAL factor, VECTOR v);


///////////////////////////////////////////////////////////////////////////////////////////
// inline functions

inline C3Point& CPolygon::operator[](int index)
{
	ASSERT(index >= 0 && index < m_n);
	return m_point[index];
}

inline C3Point& CPolygon::Point(int index)
{
	ASSERT(index >= 0 && index < m_n);
	return m_point[index];
}

inline BOOL	CPolygon::SetAt(int nPos, C3Point& p)
{
	if (nPos < 0 || nPos >= m_n) return FALSE;
	m_point[nPos] = p;
	return TRUE;
}

inline BOOL Left(C3Point a, C3Point b, C3Point c)
// Returns true iff c is strictly to the left of the directed line through a to b.
{
	//return TriArea2( a, b, c ) > D2Real(0.0);		 // inefficient
	REAL CrossZ = (b.x - a.x)*(c.y - a.y) - (c.x - a.x)*(b.y - a.y);
	return (CrossZ > D2Real(0.0));
}

inline BOOL LeftOn(C3Point a, C3Point b, C3Point c)
{
	//return  TriArea2(a, b, c) >= D2Real(0.0);		// inefficient
	REAL CrossZ = (b.x - a.x)*(c.y - a.y) - (c.x - a.x)*(b.y - a.y);
	return (CrossZ >= D2Real(0.0));
}

inline BOOL Colinear(C3Point a, C3Point b, C3Point c)
{
	// return (ABS(TriArea2(a, b, c)) < EPSILON);	// inefficient
	REAL CrossZ = (b.x - a.x)*(c.y - a.y) - (c.x - a.x)*(b.y - a.y);
	return (ABS(CrossZ) < EPSILON);
}

inline BOOL CPolygon::IntersectedProp(C3Point& p1, C3Point& p2)
{
	REAL Length = (p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y);

	for (int i = 0; i < m_n - 1; i++) {
		REAL Distance = (p1.x - m_point[i].x)*(p1.x - m_point[i].x)
			+ (p1.y - m_point[i].y)*(p1.y - m_point[i].y);
		if (Distance > Length) continue;

		if (IntersectProp(p1, p2, m_point[i], m_point[i + 1])) return TRUE;
	}
	return FALSE;
}

inline BOOL CPolygon::Intersected(C3Point& p1, C3Point& p2)
{
	REAL Length = (p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y);

	for (int i = 0; i < m_n - 1; i++) {
		REAL Distance = (p1.x - m_point[i].x)*(p1.x - m_point[i].x)
			+ (p1.y - m_point[i].y)*(p1.y - m_point[i].y);
		if (Distance > Length) continue;

		if (Intersect(p1, p2, m_point[i], m_point[i + 1])) return TRUE;
	}
	return FALSE;
}

#endif

C3Point GetClosestPoint2D(C3Point& start, C3Point& end, C3Point& P)
// returns the point on the line defined by [start,end] that is closest to point P
// All calculations are performed in the XY plane - Z coords are ignored.
// The point calculated may lie outside [start,end]
{
if (ABS(start.x-end.x) < EPSILON)				// start-end form a vertical line
return C3Point(start.x, P.y, start.z);

if (ABS(end.y - start.y) < EPSILON)				// start-end form a horizontal line
return C3Point(P.x, start.y, start.z);

REAL Slope,Intercept, X;

Slope = (end.y - start.y) / (end.x - start.x);
Intercept = start.y - start.x*Slope;
X = Slope/(Slope*Slope+1) * (P.y - Intercept + P.x/Slope);

return C3Point(X, X*Slope + Intercept, start.z);
}

REAL Angle(C3Point p1, C3Point p2, C3Point p3)
// returns the angle (in degrees) between the 2 vectors formed from p2->p1, p2->p3.
{
double cosA;
C3Point v,u;

v = p2-p1;
u = p3-p2;

cosA = u*v / D2Real( sqrt(Real2D( u.Length2()*v.Length2() )) );
return D2Real(max(0.0, acos(cosA) * RAD2DEG));
}

REAL Angle(VECTOR v, VECTOR u)
// returns the angle (in degrees) between 2 vectors
{
REAL cosA = u*v / D2Real( sqrt(Real2D( u.Length2()*v.Length2() )) );
return D2Real(max(0.0, acos(cosA) * RAD2DEG));
}

VECTOR Normal(C3Point p1, C3Point p2, C3Point p3)
// Computs the normal (NOT unit normal) of a triangle, with points in CCW direction.
// CCW = Counter ClockWise
{
return Cross(p2-p1, p3-p1);
}

REAL TriArea2(VECTOR u, VECTOR v)
// Calculates twice the area of the 3D triangle given by p1,p2,p3, Positive if CCW
{
VECTOR CrossP = Cross(u,v);

if (CrossP.z < D2Real(0.0))
return -CrossP.Length();
else
return CrossP.Length();
}

REAL TriArea2(C3Point p1, C3Point p2, C3Point p3)
// Calculates twice the area of the 3D triangle given by p1,p2,p3, Positive if CCW
{
VECTOR CrossP = Cross(p2-p1, p3-p1);

if (CrossP.z < D2Real(0.0))
return -CrossP.Length();
else
return CrossP.Length();
}

inline BOOL Xor(BOOL x, BOOL y)
// XOR: Arguments are negated to ensure that they are 0/1. Then the bitwise Xor operator may
// apply.	(This idea is due to Michael Baldwin.)
{
return	!x ^ !y;
}

BOOL IntersectProp(C3Point a, C3Point b, C3Point c, C3Point d)
// Returns true iff ab properly intersects cd: they share a point interior to both segments.
// The properness of the intersection is ensured by using strict leftness.
{
// Eliminate improper cases.
if (Colinear(a, b, c) || Colinear(a, b, d) || Colinear(c, d, a) || Colinear(c, d, b))
return FALSE;

return Xor(Left(a, b, c), Left(a, b, d)) && Xor(Left(c, d, a), Left(c, d, b));
}

BOOL Between(C3Point a, C3Point b, C3Point c)
// Returns TRUE iff (a,b,c) are collinear and point c lies on the closed segement ab.
{
	if (!Colinear(a, b, c))
		return FALSE;

	// If ab not vertical, check betweenness on x; else on y.
	if (a.x != b.x)
		return	((a.x <= c.x) && (c.x <= b.x)) ||
		((a.x >= c.x) && (c.x >= b.x));
	else
		return	((a.y <= c.y) && (c.y <= b.y)) ||
		((a.y >= c.y) && (c.y >= b.y));
}

BOOL Intersect(C3Point a, C3Point b, C3Point c, C3Point d)
// Returns true iff segments ab and cd intersect, properly or improperly.
{
	if (IntersectProp(a, b, c, d))
		return TRUE;
	else if (Between(a, b, c) || Between(a, b, d) || Between(c, d, a) || Between(c, d, b))
		return TRUE;
	else
		return FALSE;
}

/////////////////////////////////////////////////////////////////////////////////////////////
// General C3Point/VECTOR operations

BOOL C3Point::operator==(C3Point& P)
{
	if (ABS(x - P.x) > EPSILON) return FALSE;
	if (ABS(y - P.y) > EPSILON) return FALSE;
	if (ABS(z - P.z) > EPSILON) return FALSE;
	return TRUE;
}

void C3Point::Normalise()
{
	REAL length = Length();
	if (length == D2Real(0.0)) return;
	Scale(D2Real(1.0) / length);
}

/////////////////////////////////////////////////////////////////////////////
// Class CPolygon - constructors, destructors and operations

CPolygon::CPolygon()
{
	m_point = NULL;
	m_n = 0;
	//m_bFill	   = FALSE;
	//m_crColour = 0;
}

CPolygon::CPolygon(int n)
{
	if (!n)
		m_point = NULL;
	else {
		m_point = (C3Point*)malloc(n * sizeof(C3Point));
		if (m_point == NULL)
			AfxMessageBox("Unable to allocate sufficient memory for polygon");
	}

	//	m_crColour = 0;
	//	m_bFill    = FALSE;
	m_n = (m_point == NULL) ? 0 : n;
}

CPolygon::~CPolygon()
{
	if (m_point != NULL) free(m_point);
	m_point = NULL;
	m_n = 0;
}

void CPolygon::operator=(CPolygon &P)
{
	if (this == &P) return;

	SetSize(P.GetSize());

	for (int i = 0; i<GetSize(); i++) m_point[i] = P[i];
	//	m_crColour = P.m_crColour;
	//	m_bFill    = P.m_bFill;
}

BOOL CPolygon::Closed()
{
	if (ABS(m_point[GetSize() - 1].x - m_point[0].x) > EPSILON) return FALSE;
	if (ABS(m_point[GetSize() - 1].y - m_point[0].y) > EPSILON) return FALSE;
	if (ABS(m_point[GetSize() - 1].z - m_point[0].z) > EPSILON) return FALSE;
	return TRUE;
}

BOOL CPolygon::SetSize(int nSize)
{
	// Case 1: Set polygon as empty
	if (nSize == 0) {
		if (m_point) free(m_point);
		m_point = NULL;
		m_n = 0;
		return TRUE;
	}

	// Case 2: Allocate new memory for polygon
	if (m_point == NULL) {
		m_point = (C3Point*)malloc(nSize * sizeof(C3Point));
		if (m_point == NULL) {
			m_n = 0;
			return Error(NULL, "Low on memory: \nUnable to allocate memory for %d points.", nSize);
		}
		else {
			m_n = nSize;
			return TRUE;
		}
	}

	// Case 3: Resize existing polygon

	// Try and resize memory. If it doesn't work - leave polygon
	// how it was to begin with.
	C3Point* points = (C3Point*)realloc(m_point, nSize * sizeof(C3Point));
	if (points == NULL)
		return Error(NULL, "Low on memory:\nUnable to resize polygon to %d points.", nSize);

	m_point = points;
	m_n = nSize;
	return TRUE;
}

BOOL CPolygon::Add(C3Point P)
// Add point to polygon
{
	if (!SetSize(GetSize() + 1)) return FALSE;
	m_point[GetSize() - 1] = P;
	return TRUE;
}

void CPolygon::Delete(int nPosition)
{
	for (int k = nPosition; k < GetSize() - 1; k++)
		m_point[k] = m_point[k + 1];
	m_n--;
}

BOOL CPolygon::InsertAt(int nPosition, C3Point P)
{
	if (!SetSize(GetSize() + 1)) return FALSE;
	for (int k = GetSize() - 1; k > nPosition; k--)
		m_point[k] = m_point[k - 1];
	m_point[nPosition] = P;
	return TRUE;
}

inline void CPolygon::FreeExtra()
{
	SetSize(GetSize());
}

int CPolygon::PointSeparation(int Point1, int Point2)
{
	ASSERT(Point1 >= 0 && Point1 < GetSize());
	ASSERT(Point2 >= 0 && Point2 < GetSize());

	int nDistance;

	if (!Closed()) {
		nDistance = Point2 - Point1;
	}
	else {
		nDistance = abs(Point2 - Point1);
		nDistance = min(nDistance, abs(GetSize() - 1 - nDistance));
	}
	return nDistance;
}

BOOL CPolygon::GetAttributes(REAL *pArea, C3Point *pCentroid, C3Point *pNorm,
	REAL *pSlope, REAL *pAspect)
	// Calculates and returns the polygons Area, centroid, norm, slope and aspect.
{
	C3Point SubMidPoint;
	REAL    SubArea;
	VECTOR  SubNorm;
	int nNumUniquePoints = (Closed()) ? GetSize() - 1 : GetSize();

	*pArea = D2Real(0.0);        // Partial area sum
	*pNorm = C3Point(D2Real(0.0), D2Real(0.0), D2Real(0.0));
	*pCentroid = C3Point(D2Real(0.0), D2Real(0.0), D2Real(0.0));

	CPolygon P(nNumUniquePoints);	// Save current polygon
	if (!P.GetSize()) return FALSE;
	for (int i = 0; i < P.GetSize(); i++) P[i] = m_point[i];

	// Start triangulating
	while (P.GetSize() > 3) {
		BOOL bCornerCut = FALSE;
		for (i = 0; i < P.GetSize(); i++) {

			int iPlus1 = i + 1;        if (iPlus1 == P.GetSize()) iPlus1 = 0;
			int iPlus2 = (iPlus1 + 1); if (iPlus2 == P.GetSize()) iPlus2 = 0;

			if (P.Diagonal(i, iPlus2)) {

				SubArea = TriArea2(P[i], P[iPlus1], P[iPlus2]);
				SubMidPoint = P[i] + P[iPlus1] + P[iPlus2];
				SubNorm = Normal(P[i], P[iPlus1], P[iPlus2]);

				*pArea += SubArea;
				*pCentroid += (SubMidPoint * SubArea);
				*pNorm += (SubNorm * SubArea);

				P.Delete(iPlus1);
				bCornerCut = TRUE;
				break;
			}
			if (Colinear(P[i], P[iPlus1], P[iPlus2])) {
				P.Delete(iPlus1);
				bCornerCut = TRUE;
				break;
			}
		}
		if (!bCornerCut) break;		// Couldn't cut at all!
	}

	// Should be left with a single triangle
	//ASSERT(P.GetSize() == 3);

	SubArea = TriArea2(P[0], P[1], P[2]);	*pArea += SubArea;
	SubMidPoint = P[0] + P[1] + P[2];			*pCentroid += (SubMidPoint * SubArea);
	SubNorm = Normal(P[0], P[1], P[2]);		*pNorm += (SubNorm * SubArea);

	*pCentroid /= 3.0;
	pNorm->Normalise();

	if (*pArea > EPSILON) 		// Triangle or greater
		*pCentroid /= (*pArea);
	else 						// all points coincident or colinear, so get average
	{
		*pCentroid = C3Point(D2Real(0.0), D2Real(0.0), D2Real(0.0));
		for (i = 0; i<nNumUniquePoints; i++) *pCentroid += m_point[i];
		*pCentroid /= Int2Real(nNumUniquePoints);
	}
	*pArea = (*pArea < D2Real(0.0)) ? D2Real(-0.5) * *pArea : D2Real(0.5) * *pArea;

	// Slope ( Slope = 1/Slope(Norm) )
	if (pNorm->z < EPSILON)
		*pSlope = REAL_MAX;
	else
		*pSlope = D2Real(sqrt(Real2D(pNorm->x*pNorm->x + pNorm->y*pNorm->y))) / pNorm->z;

	// Aspect
	if (*pSlope < 0.01)
		*pAspect = D2Real(0.0);
	else {
		*pAspect = D2Real(atan2(Real2D(pNorm->y), Real2D(pNorm->x))) * RAD2DEG;
		*pAspect = D2Real(90.0) - *pAspect;
		if (*pAspect < D2Real(0.0)) *pAspect += D2Real(360.0);
	}

	return TRUE;
}

REAL CPolygon::Area()
// Returns the area of the polygon.
{
	REAL sum = D2Real(0.0);        // Partial area sum

	for (int i = 1; i < GetSize() - 1; i++)
		sum += TriArea2(m_point[0], m_point[i], m_point[i + 1]);

	if (sum < D2Real(0.0)) sum = -sum;
	return D2Real(0.5) * sum;
}

C3Point CPolygon::Centroid()
{
	static REAL TotalArea;
	static C3Point Centre;

	Centre = C3Point(D2Real(0.0), D2Real(0.0), D2Real(0.0));
	TotalArea = D2Real(0.0);

	for (int i = 0; i < GetSize() - 2; i++) {
		C3Point MidPoint = (Point(0) + Point(i + 1) + Point(i + 2)) / 3.0;
		REAL TArea = TriArea2(Point(0), Point(i + 1), Point(i + 2));

		MidPoint.Scale(TArea);		// Wieght current triangle midpoint by area.
		TotalArea += TArea;
		Centre += MidPoint;
	}

	if (TotalArea > EPSILON) 		// Triangle or greater
	{
		Centre.Scale(D2Real(1.0) / TotalArea);
		return Centre;
	}
	else 							// all points coincident or colinear
	{
		Centre = C3Point(D2Real(0.0), D2Real(0.0), D2Real(0.0));
		if (Closed()) {
			for (i = 0; i<GetSize() - 1; i++) Centre += m_point[i];
			Centre.Scale(D2Real(1.0 / (double)(GetSize() - 1)));
		}
		else {
			for (i = 0; i<GetSize(); i++) Centre += m_point[i];
			Centre.Scale(D2Real(1.0 / (double)GetSize()));
		}
		return Centre;
	}
}

REAL CPolygon::SegmentLength(int start, int end)
{
	int i;
	REAL Width = D2Real(0.0);
	VECTOR v;

	if ((start < 0) || (end < 0) || (start >= GetSize()) || (end > GetSize()))
		return Width;

	if (!start && (end == GetSize())) {		// Full perimeter length
		for (i = 0; i < GetSize() - 1; i++) {
			v = m_point[i + 1] - m_point[i];
			Width += v.Length();
		}
		v = m_point[0] - m_point[GetSize() - 1];
		Width += v.Length();
		return Width;
	}

	if (start > end) {
		for (i = start; i < GetSize() - 1; i++) {
			v = m_point[i + 1] - m_point[i];
			Width += v.Length();
		}
		v = m_point[0] - m_point[GetSize() - 1];
		Width += v.Length();
		for (i = 0; i < end; i++) {
			v = m_point[i + 1] - m_point[i];
			Width += v.Length();
		}
	}
	else if (start < end) {
		for (int i = start; i < end; i++) {
			v = m_point[i + 1] - m_point[i];
			Width += v.Length();
		}
	}
	// else right == left, so do nothing and return 0.0

	return Width;
}

// Given a C3Point, returns the nearest C3Point on the given polygon, with the option
// of also returning the index into the CPolygon point array of that point.
// Proximity is based on 2D, not 3D calculations.
C3Point CPolygon::GetClosestPoint(C3Point p, int *nIndex=NULL)
{
	REAL MinDistance = REAL_MAX;
	int index;

	for (int i = 0; i < GetSize(); i++) {
		REAL Distance = (p.x - m_point[i].x)*(p.x - m_point[i].x)
			+ (p.y - m_point[i].y)*(p.y - m_point[i].y);
		if (Distance < MinDistance) {
			MinDistance = Distance;
			index = i;
		}
	}
	if (nIndex) *nIndex = index;
	return m_point[index];
}

BOOL CPolygon::Diagonalie(int i, int j)
// Returns TRUE iff (v_i, v_j) is a proper internal *or* external diagonal of this polygon,
// *ignoring edges incident to v_i and v_j*.
{
	// For each edge (k,k+1) of P
	for (int k = 0; k < GetSize(); k++) {

		int kPlus1 = (k + 1) % GetSize();

		// Skip edges incident to i or j
		if (!((k == i) || (kPlus1 == i) || (k == j) || (kPlus1 == j)))
			if (Intersect(m_point[i], m_point[j], m_point[k], m_point[kPlus1]))
				return	FALSE;
	}
	return	TRUE;
}

BOOL CPolygon::InCone(int i, int j)
// 	Returns true iff the diagonal (i,j) is striclty internal to the polygon in
//  the neighborhood of the i endpoint.
{
	int	iPlus1 = (i + 1) % GetSize();
	int	iMinus1 = (i + GetSize() - 1) % GetSize();

	// If P[i] is a convex vertex [ i+1 left or on (i-1,i) ].
	if (LeftOn(m_point[iMinus1], m_point[i], m_point[iPlus1]))
		return	Left(m_point[i], m_point[j], m_point[iMinus1])
		&& Left(m_point[j], m_point[i], m_point[iPlus1]);

	// Assume (i-1,i,i+1) not collinear.
	// else v_i is reflex.
	else
		return	!(LeftOn(m_point[i], m_point[j], m_point[iPlus1])
			&& LeftOn(m_point[j], m_point[i], m_point[iMinus1]));
}

BOOL CPolygon::Diagonal(int i, int j)
// Returns TRUE iff (v_i, v_j) is a proper internal diagonal of P.
{
	return InCone(i, j) && Diagonalie(i, j);
}

BOOL CPolygon::Triangulate(CPolygon* TriPoly)
// Triangulates this polygon and saves triangle edges in TriPoly.
// Triangles are stored CCW, with each set of 3 consecutive points in TriPoly
// representing 1 triangle.
// Assumes this polygon is closed.
{
	if (GetSize() < 4) return FALSE;

	if (!TriPoly->SetSize((GetSize() - 3) * 3))	 // Resize to max size needed, but set TriPoly.GetSize()=0
		return FALSE;						 // so it can be incremented in the loop.
	TriPoly->m_n = 0;						 // This is a paranoia kludge in case the trianglulation
											 // does not find all triangles needed.

	CPolygon P(GetSize() - 1);				 // Save current polygon
	if (!P.GetSize()) return FALSE;
	for (int i = 0; i < P.GetSize(); i++) P[i] = m_point[i];

	// Start triangulating
	while (P.GetSize() > 3) {
		BOOL bCornerCut = FALSE;
		for (i = 0; i < P.GetSize(); i++) {

			int iPlus1 = i + 1;        if (iPlus1 == P.GetSize()) iPlus1 = 0;
			int iPlus2 = (iPlus1 + 1); if (iPlus2 == P.GetSize()) iPlus2 = 0;

			if (P.Diagonal(i, iPlus2)) {

				(*TriPoly)[TriPoly->m_n++] = P[i];
				(*TriPoly)[TriPoly->m_n++] = P[iPlus1];
				(*TriPoly)[TriPoly->m_n++] = P[iPlus2];

				P.Delete(iPlus1);
				bCornerCut = TRUE;
				break;
			}
			if (Colinear(P[i], P[iPlus1], P[iPlus2])) {
				P.Delete(iPlus1);
				bCornerCut = TRUE;
				break;
			}
		}
		if (!bCornerCut) {		// Error - bad poly
			TriPoly->SetSize(TriPoly->GetSize());		// resize to the actual size needed.
			return FALSE;
		}
	}

	// Should be left with a single triangle
	ASSERT(P.GetSize() == 3);
	(*TriPoly)[TriPoly->m_n++] = P[0];
	(*TriPoly)[TriPoly->m_n++] = P[1];
	(*TriPoly)[TriPoly->m_n++] = P[2];

	TriPoly->SetSize(TriPoly->GetSize());		// Now resize to the actual size needed.

	return TRUE;
}

BOOL CPolygon::CPTriangulate(CPolygon* TriPoly, C3Point C)
// Triangulates polygon P and saves triangle edges in TriPoly.
// Triangles are stored CCW, with each set of 3 consecutive points in TriPoly
// representing 1 triangle.
// Assumes polygon P is closed.
{
	if (GetSize() == 4) {
		if (!TriPoly->SetSize(3)) return FALSE;
		for (int i = 0; i<3; i++) (*TriPoly)[i] = m_point[i];
	}
	else
	{
		if (!TriPoly->SetSize((m_n - 1) * 3)) return FALSE;
		TriPoly->m_n = 0;
		for (int i = 0; i < (m_n - 1); i++) {
			(*TriPoly)[(TriPoly->m_n)++] = C;
			(*TriPoly)[(TriPoly->m_n)++] = m_point[i];
			(*TriPoly)[(TriPoly->m_n)++] = m_point[i + 1];
		}
	}
	return TRUE;
}

void CPolygon::Rationalise(int nAngle)
// Combines adjacent line segments if the angle between them is less than nAngle.
{
	for (int i = 1; i<(GetSize() - 1); i++)
		if (Angle(m_point[i - 1], m_point[i], m_point[i + 1]) < nAngle)
			Delete(i);

	SetSize(GetSize());
}

void CPolygon::Translate(VECTOR v)
{
	for (int j = 0; j<GetSize(); j++) m_point[j] += v;
}

BOOL CPolygon::InSpan(int start, int end, int index)
{
	if ((index < 0) || (index >= GetSize())) return FALSE;

	if (start <= end)
		return ((index >= start) && (index <= end));

	// (start > end) => the section spanned by [start, end] crosses over the 0 point
	return !((index > end) && (index < start));

	// Alternate (longer) method
	//if ( ((index >= start) && (index <= GetSize())) || ((index >=0) && (index <= end)) )
	//	return TRUE;
	//return FALSE;
}

BOOL CPolygon::InSpanProper(int start, int end, int index)
{
	if ((index < 0) || (index >= GetSize())) return FALSE;

	if (start <= end)
		return ((index > start) && (index < end));

	// (start > end) => the section spanned by [start, end] crosses over the 0 point
	return !((index >= end) && (index <= start));
}

BOOL CPolygon::PointIn(C3Point P)
// Tests if point within polygon, or on an edge or vertex, by shooting a ray along x axis
{
	int     j, inside_flag, xflag0;
	REAL    dv0;
	int     crossings, yflag0, yflag1;
	C3Point Vertex0, Vertex1;

	Vertex0 = m_point[GetSize() - 1];

	// get test bit for above/below Y axis
	yflag0 = (dv0 = Vertex0.y - P.y) >= 0.0;

	crossings = 0;
	for (j = 0; j < GetSize(); j++) {

		// cleverness:  bobble between filling endpoints of edges, so
		// that the previous edge's shared endpoint is maintained.
		if (j & 0x1) {
			Vertex0 = m_point[j];
			yflag0 = (dv0 = Vertex0.y - P.y) >= 0.0;
		}
		else {
			Vertex1 = m_point[j];
			yflag1 = (Vertex1.y >= P.y);
		}

		// check if points not both above/below X axis - can't hit ray
		if (yflag0 != yflag1) {
			// check if points on same side of Y axis
			if ((xflag0 = (Vertex0.x >= P.x)) == (Vertex1.x >= P.x)) {

				if (xflag0) crossings++;
			}
			else {
				// compute intersection of pgon segment with X ray, note
				// if > point's X.

				crossings += (Vertex0.x -
					dv0*(Vertex1.x - Vertex0.x) / (Vertex1.y - Vertex0.y)) >= P.x;
			}
		}
	}

	// test if crossings is odd
	// if all we care about is winding number > 0, then just:
	//       inside_flag = crossings > 0;

	inside_flag = crossings & 0x01;

	return (inside_flag);
}

BOOL CPolygon::DelauneyTri(CPolygon *TriPoly)
// 2D Delauney triangulation in the X-Y plane. (Z coordinates of polygon vertices ignored)
{
	int	i, j, k, m;					// indices of four points
	REAL xn, yn, zn;				// outward vector normal to (i,j,k)
	int	flag;						// TRUE if m above of (i,j,k)
	REAL *z;

	ASSERT(GetSize() > 2);

	if (!TriPoly->SetSize((GetSize() - 2) * 3)) // Resize to max size needed, but set
		return FALSE;						// TriPoly.m_n=0 so it can be incremented
	TriPoly->m_n = 0;						// in the loop.

	z = new REAL[GetSize()];
	if (z == NULL) return FALSE;

	for (i = 0; i<GetSize(); i++)
		z[i] = m_point[i].x*m_point[i].x + m_point[i].y*m_point[i].y;

	// For each triple (i,j,k)
	for (i = 0; i < GetSize() - 2; i++)
		for (j = i + 1; j < GetSize(); j++)
			for (k = i + 1; k < GetSize(); k++)
				if (j != k) {

					// Compute normal to triangle (i,j,k).
					xn = (m_point[j].y - m_point[i].y)*(z[k] - z[i]) - (m_point[k].y - m_point[i].y)*(z[j] - z[i]);
					yn = (m_point[k].x - m_point[i].x)*(z[j] - z[i]) - (m_point[j].x - m_point[i].x)*(z[k] - z[i]);
					zn = (m_point[j].x - m_point[i].x)*(m_point[k].y - m_point[i].y)
						- (m_point[k].x - m_point[i].x)*(m_point[j].y - m_point[i].y);
					flag = (zn < 0);
					if (flag)		// Only examine faces on bottom of paraboloid: zn < 0.
						for (m = 0; m < GetSize(); m++)	// For each other point m check if m above (i,j,k).
							flag = flag &&
							((m_point[m].x - m_point[i].x)*xn +
							(m_point[m].y - m_point[i].y)*yn + (z[m] - z[i])*zn <= 0);
					if (flag) {
						(*TriPoly)[TriPoly->m_n++] = m_point[i];
						(*TriPoly)[TriPoly->m_n++] = m_point[j];
						(*TriPoly)[TriPoly->m_n++] = m_point[k];
					}
				}
	delete[] z;
	TriPoly->SetSize(TriPoly->m_n);		// Now resize to the actual size needed.
	return TRUE;
}

BOOL CPolygon::LoadXY(LPCTSTR Filename, REAL Zdefault= D2Real(0.0) )
// Loads the polygon in the file "Filename"
{
	float x, y;
	FILE *fp;
	int nNum;
	char buffer[100];

	// empty polygon
	RemoveAll();

	// open file for reading
	if (!FileOpen(&fp, Filename, "r"))
		return FALSE;

	// Get no. of vertices
	if (fscanf(fp, "%d", &nNum) != 1) {
		fclose(fp);
		return FALSE;
	}
	// read off rest of line
	fgets(buffer, 100, fp);

	// Get some memory for polygon
	if (!SetSize(nNum)) {
		fclose(fp);
		return FALSE;
	}

	// read in polygon points (should do some error checking here...)
	for (int i = 0; i<nNum; i++) {
		fscanf(fp, "%f %f", &x, &y);
		m_point[i] = C3Point(F2Real(x), F2Real(y), Zdefault);
	}
	fclose(fp);

	return TRUE;
}

BOOL CPolygon::LoadXY(FILE* fp, REAL Zdefault = D2Real(0.0) )
// Loads the polygon in the already open file, leaving it open
{
	float x, y;
	int nNum;
	char buffer[100];

	RemoveAll();

	if (fscanf(fp, "%d", &nNum) != 1) return FALSE;	// get No. points in polygon
	fgets(buffer, 100, fp);							// read off rest of line
	if (!SetSize(nNum))		     return FALSE;		// get memory for polygon

													// read in polygon
	for (int i = 0; i<nNum; i++) {
		fscanf(fp, "%f %f", &x, &y);
		m_point[i] = C3Point(F2Real(x), F2Real(y), Zdefault);
	}

	return TRUE;
}


BOOL CPolygon::LoadXYZ(LPCTSTR Filename, BOOL bWarn=TRUE)
// Loads the polygon in the file "Filename". If bWarn = TRUE it will post an
// error message if the file couldn't be loaded.
{
	float x, y, z;
	FILE *fp;

	if (!FileOpen(&fp, Filename, "r", bWarn)) {
		RemoveAll();
		return FALSE;
	}

	while (fscanf(fp, "%f %f %f", &x, &y, &z) == 3)
		Add(C3Point(x, y, z));
	fclose(fp);

	return TRUE;
}

BOOL CPolygon::LoadXYZ(FILE* fp)
// Loads the polygon in the already open file, leaving it open
{
	double x, y, z;
	int nNum;
	char buffer[100];

	RemoveAll();

	if (fscanf(fp, "%d", &nNum) != 1) return FALSE;	// get No. points in polygon
	fgets(buffer, 100, fp);							// read off rest of line
	if (!SetSize(nNum))		     return FALSE;		// get memory for polygon

													// read in polygon
	for (int i = 0; i<nNum; i++) {
		fscanf(fp, "%lf %lf %lf", &x, &y, &z);
		m_point[i] = C3Point(D2Real(x), D2Real(y), D2Real(z));
	}

	return TRUE;
}

BOOL CPolygon::Save(LPCTSTR Filename, BOOL bAsPoints= FALSE, BOOL bWarn= TRUE)
{
	FILE *fp;

	if (!FileOpen(&fp, Filename, "w", bWarn))
		return FALSE;

	if (bAsPoints) {
		for (int i = 0; i < GetSize(); i++)
			fprintf(fp, "%10.2f %10.2f %10.2f", m_point[i].x, m_point[i].y, m_point[i].z);
	}
	else {
		fprintf(fp, "%6d %10.2f\n", GetSize(), m_point[0].z);
		for (int i = 0; i < GetSize(); i++) {
			fprintf(fp, "%10.2f %10.2f", m_point[i].x, m_point[i].y);
			if ((i + 1) % 4 == 0) fprintf(fp, "\n");
		}
		if ((GetSize() + 1) % 4) fprintf(fp, "\n");
	}

	fclose(fp);
	return TRUE;
}


// Natural and Clamped Cubic Splines
//
// Input:  A CPolygon of N points (x_i,y_i), 0 <= i <= N-1, which are sampled
// from a function, y_i = f(x_i).  The function f is unknown.  For natural
// cubic splines, it is assumed f"(x_0) = f"(x_N-1) = 0.  For clamped cubic
// splines, the derivatives f'(x_0) and f'(x_N-1) are user-specified.
//
// Output: b_i, c_i, d_i, 0 <= i <= N-2, which are coefficients for the cubic
// spline S_i(x) = a_i + b_i(x-x_i) + c_i(x-x_i)^2 + d_i(x-x_i)^3 for
// x_i <= x < x_{i+1}.
//
// Algorithm implemented from
//    Numerical Analysis, 3rd edition
//    Richard L. Burden and J. Douglas Faires
//    Prindle, Weber & Schmidt
//    Boston, 1985, pp. 122-124.
//-----------------------------------------------------------------------------

void CPolygon::NaturalSpline(double*& b, double*& c, double*& d)
{
	const double oneThird = 1.0 / 3.0;

	int i;
	double* h = new double[GetSize() - 1];
	double* hdiff = new double[GetSize() - 1];
	double* alpha = new double[GetSize() - 1];

	for (i = 0; i < GetSize() - 1; i++)
		h[i] = m_point[i + 1].x - m_point[i].x;

	for (i = 1; i < GetSize() - 1; i++)
		hdiff[i] = m_point[i + 1].x - m_point[i - 1].x;

	for (i = 1; i < GetSize() - 1; i++)
	{
		double numer = 3.0*(m_point[i + 1].y*h[i - 1] - m_point[i].y*hdiff[i] + m_point[i - 1].y*h[i]);
		double denom = h[i - 1] * h[i];
		alpha[i] = numer / denom;
	}

	double* ell = new double[GetSize()];
	double* mu = new double[GetSize() - 1];
	double* z = new double[GetSize()];
	double recip;

	ell[0] = 1.0;
	mu[0] = 0.0;
	z[0] = 0.0;

	for (i = 1; i < GetSize() - 1; i++)
	{
		ell[i] = 2.0*hdiff[i] - h[i - 1] * mu[i - 1];
		recip = 1.0 / ell[i];
		mu[i] = recip*h[i];
		z[i] = recip*(alpha[i] - h[i - 1] * z[i - 1]);
	}
	ell[GetSize() - 1] = 1.0;
	z[GetSize() - 1] = 0.0;

	b = new double[GetSize() - 1];
	c = new double[GetSize()];
	d = new double[GetSize() - 1];

	c[GetSize() - 1] = 0.0;

	for (i = GetSize() - 2; i >= 0; i--)
	{
		c[i] = z[i] - mu[i] * c[i + 1];
		recip = 1.0 / h[i];
		b[i] = recip*(m_point[i + 1].y - m_point[i].y) - h[i] * (c[i + 1] + 2.0*c[i])*oneThird;
		d[i] = oneThird*recip*(c[i + 1] - c[i]);
	}

	delete[] h;
	delete[] hdiff;
	delete[] alpha;
	delete[] ell;
	delete[] mu;
	delete[] z;
}

REAL CPolygon::Curvature(int nIndex, int nSampleSize)
{
	ASSERT(nIndex >= 0 && nIndex < GetSize());

	// Get a range of point on the polygon to sample
	int nMinPt = (nSampleSize > nIndex) ? 0 : nIndex - nSampleSize;
	int nMaxPt = (nIndex + nSampleSize >= GetSize()) ? GetSize() - 1 : nIndex + nSampleSize;

	// Store these points in a temporary polygon
	CPolygon XVals(nMaxPt - nMinPt + 1),
		YVals(nMaxPt - nMinPt + 1);

	REAL IndexDistance = 0.0, distance = 0.0;
	for (int i = nMinPt; i <= nMaxPt; i++) {
		if (i > nMinPt)
			distance += D2Real(sqrt((m_point[i].x - m_point[i - 1].x)*(m_point[i].x - m_point[i - 1].x)
				+ (m_point[i].y - m_point[i - 1].y)*(m_point[i].y - m_point[i - 1].y)));

		XVals[i].x = YVals[i].x = distance;
		XVals[i].y = m_point[i].x;
		YVals[i].y = m_point[i].y;
		if (i == nIndex)
			IndexDistance = distance;
	}

	// fit a spline to the points in the temp polygon.
	double *b1, *c1, *d1, *b2, *c2, *d2;
	XVals.NaturalSpline(b1, c1, d1);
	YVals.NaturalSpline(b2, c2, d2);

	// The point in question is nIndex-nMinPt. The spline curve for
	// this point is
	int nPoint = nIndex - nMinPt;

	double numerator = b1[nPoint] * 2.0*c2[nPoint] - b2[nPoint] * 2.0*c1[nPoint];
	double denomenator = pow(b1[nPoint] * b1[nPoint] + b2[nPoint] * b2[nPoint], 1.5);

	delete[] b1; delete[] c1; delete[] d1;
	delete[] b2; delete[] c2; delete[] d2;

	if (denomenator > 0)
		return D2Real(numerator / denomenator);
	else
		return D2Real(0.0);  // could be nonzero in the limit
}

REAL CPolygon::Curvature(int i)
// Calculates the curvature for the segment i, defined by points i and i+1
{
	VECTOR dRdsA, dRdsB, CurvVector;
	REAL Length, LengthFracA, LengthFracB;

	if (!i || i == GetSize() - 1) return 0.0;

	ASSERT(i > 0 && i < GetSize() - 1);

	// if R(t) is a parametric curve with arc length s, then the tangent vector
	// to the curve R(t) is T(t) = R'(t) / |R(t)|, which can be rewritten as
	// T(s) = dR/ds

	// Calculate unit tangent vector to curve using points i and i-1
	Length = D2Real(sqrt((m_point[i].x - m_point[i - 1].x)*(m_point[i].x - m_point[i - 1].x) +
		(m_point[i].y - m_point[i - 1].y)*(m_point[i].y - m_point[i - 1].y)));
	ASSERT(Length > D2Real(0.0));

	LengthFracA = D2Real(1.0) / Length;
	dRdsA.x = (m_point[i].x - m_point[i - 1].x) * LengthFracA;
	dRdsA.y = (m_point[i].y - m_point[i - 1].y) * LengthFracA;

	// Calculate unit tangent vector to curve using points i and i+1
	Length = D2Real(sqrt((m_point[i + 1].x - m_point[i].x)*(m_point[i + 1].x - m_point[i].x) +
		(m_point[i + 1].y - m_point[i].y)*(m_point[i + 1].y - m_point[i].y)));
	ASSERT(Length > D2Real(0.0));

	LengthFracB = D2Real(1.0) / Length;
	dRdsB.x = (m_point[i + 1].x - m_point[i].x) * LengthFracB;
	dRdsB.y = (m_point[i + 1].y - m_point[i].y) * LengthFracB;

	// The curvature is defined as k(s) = |dT/ds| ( = |T'|/|R'|, '=d/dt)
	// Warning: dodgy averaging used here :)

	CurvVector.x = (dRdsB.x - dRdsA.x) * LengthFracA;
	CurvVector.y = (dRdsB.y - dRdsA.y) * LengthFracA;

	REAL Curvature = D2Real(sqrt(CurvVector.x*CurvVector.x + CurvVector.y*CurvVector.y));

	if (!Left(m_point[i - 1], m_point[i], m_point[i + 1]))
		Curvature = -Curvature;

	return Curvature;
}

*/

/*
static long floatToLong(float f)
{
	// Converts a floating point number into an integer.
	// Fractional values are truncated as in ANSI C.
	// About 5 to 6 times faster than a standard typecast to an integer.
	long fpBits = *reinterpret_cast<const long*>(&f);
	long shift = 23 - (((fpBits & 0x7fffffff) >> 23) - 127);
	long result = ((fpBits & 0x7fffff) | (1 << 23)) >> shift;
	result = (result ^ (fpBits >> 31)) - (fpBits >> 31);
	result &= ~((((fpBits & 0x7fffffff) >> 23) - 127) >> 31);
	return result;
}

class Math
{
public:

static void cartesianToSpherical(float x, float y, float z,
float &rho, float &phi, float &theta)
{
// All angles are in radians.
// rho = distance from origin O to point P (i.e., length of OP)
// phi = angle between OP and the XZ plane
// theta = angle between X-axis and OP projected onto XZ plane

rho = sqrtf((x * x) + (y * y) + (z * z));
phi = asinf(y / rho);
theta = atan2f(z, x);
}

static void sphericalToCartesian(float rho, float phi, float theta,
float &x, float &y, float &z)
{
// All angles are in radians.
// rho = distance from origin O to point P (i.e., length of OP)
// phi = angle between OP and the XZ plane
// theta = angle between X-axis and OP projected onto XZ plane

x = rho * cosf(phi) * cosf(theta);
y = rho * sinf(phi);
z = rho * cosf(phi) * sinf(theta);
}
};

*/

/*

	/** Return next, with cycling, in a series of N non-negative integers.
	inline size_t next(size_t i, size_t N) {
		return (i + 1) % N;
	}

	/** Return previous, with cycling, in a series of N non-negative integers.
	inline size_t prev(size_t i, size_t N) {
		return i ? (i - 1) : (N - 1);
	}

	/** Cyclic permutation of the set { 0, 1 }, starting with 'first'.
	inline void cyclic_permutation(size_t first, size_t& i, size_t& j) {
		i = first;
		j = next(i, 2);
	}

	/** Cyclic permutation of the set { 0, 1, 2 }, starting with 'first'.
	inline void cyclic_permutation(size_t first, size_t& i, size_t& j, size_t& k)
	{
		i = first;
		j = next(i, 3);
		k = next(j, 3);
	}

	/** Cyclic permutation of the set { 0, 1, 2, 3 }, starting with 'first'.
	inline void cyclic_permutation(
		size_t first, size_t& i, size_t& j, size_t& k, size_t& l)
	{
		i = first;
		j = next(i, 4);
		k = next(j, 4);
		l = next(k, 4);
	}


	/** Index of maximum of 3 values.
	template < typename T >
	size_t index_of_max(T a, T b, T c) {
		return a > b ? (c > a ? 2 : 0) : (b > c ? 1 : 2);
	}

	/** Index of maximum of 3 values by magnitude.
	template < typename T >
	size_t index_of_max_abs(T a, T b, T c) {
		return index_of_max(std::fabs(a), std::fabs(b), std::fabs(c));
	}

	/** Index of minimum of 3 values.
	template < typename T >
	size_t index_of_min(T a, T b, T c) {
		return a < b ? (c < a ? 2 : 0) : (b < c ? 1 : 2);
	}

	/** Index of minimum of 3 values by magnitude.
	template < typename T >
	size_t index_of_min_abs(T a, T b, T c) {
		return index_of_min(std::fabs(a), std::fabs(b), std::fabs(c));
	}



*/

/*
//////////////////////////////////////////////////////////////////
// Square root with lookup table (http://www.nvidia.com/developer)

#define FP_BITS(fp) (* (DWORD *) &(fp))

typedef union FastSqrtUnion
{
	float f;
	unsigned int i;
} FastSqrtUnion;

static unsigned int iFastSqrtTable[0x10000];

//////////////////////////////////////////////////////////////////
// Build the square root table

void BuildSqrtTable(void)
{
	unsigned int i;
	FastSqrtUnion s;

	// Build the fast square root table
	for (i = 0; i <= 0x7FFF; i++)
	{
		// Build a float with the bit pattern i as mantissa
		// and an exponent of 0, stored as 127
		s.i = (i << 8) | (0x7F << 23);
		s.f = (float) sqrt(s.f);

		// Take the square root then strip the first 7 bits of
		// the mantissa into the table
		iFastSqrtTable[i + 0x8000] = (s.i & 0x7FFFFF);

		// Repeat the process, this time with an exponent of 1,
		// stored as 128
		s.i = (i << 8) | (0x80 << 23);
		s.f = (float) sqrt(s.f);

		iFastSqrtTable[i] = (s.i & 0x7FFFFF);
	}
}

/////////////////////////////////////////////////////////////////
// the square root function

__forceinline float FastSqrt(float n)
{
	// Check for square root of 0
	if (FP_BITS(n) == 0)
		return 0.0;

	FP_BITS(n) = iFastSqrtTable[(FP_BITS(n) >> 8) & 0xFFFF] |
		((((FP_BITS(n) - 0x3F800000) >> 1) +
		0x3F800000) & 0x7F800000);

	return n;
}

*/
/* Copyright Jukka Jylänki

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

	   http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License. */

   /** @file MathConstants.h
	   @author Jukka Jylänki
	   @brief Common mathematical constants.

	   See
	   http://www.worldwideschool.org/library/books/sci/math/MiscellaneousMathematicalConstants/toc.html
   */
   /*

   #if defined(_MSC_VER) || defined(EMSCRIPTEN)
   #define FLOAT_NAN ((float)std::numeric_limits<float>::quiet_NaN())
   #define FLOAT_INF ((float)std::numeric_limits<float>::infinity())
   #else
   #define FLOAT_NAN ((float)NAN)
   #define FLOAT_INF ((float)INFINITY)
   #endif

   MATH_BEGIN_NAMESPACE

   /// \f$\frac{1}{\sqrt{2\pi}}\f$
   const float NOT_NECESSARILY_USED recipSqrt2Pi = (float)0.3989422804014326779399460599343818684758586311649346576659258296706579258993018385012523339073069364;
   /// \f$\cos{1}\f$
   const float NOT_NECESSARILY_USED cos1 = (float)0.5403023058681397174009366074429766037323104206179222276700972553811003947744717645179518560871830893;
   /// \f$\ln{2}\f$
   const float NOT_NECESSARILY_USED ln2 = (float)0.6931471805599453094172321214581765680755001343602552541206800094933936219696947156058633269964186875;
   /// \f$\sqrt[3]{3}\f$
   const float NOT_NECESSARILY_USED cbrt3 = (float)1.4422495703074083823216383107801095883918692534993505775464161945416875968299973398547554797056452567;
   /// \f$\frac{1}{\ln{2}}\f$
   const float NOT_NECESSARILY_USED recipLn2 = (float)1.4426950408889634073599246810018921374266459541529859341354494069311092191811850798855266228935063444;
   /// Golden ratio, or \f$\frac{1+\sqrt{5}}{2}\f$
   const float NOT_NECESSARILY_USED goldenRatio = (float)1.6180339887498948482045868343656381177203091798057628621354486227052604628189024497072072041893911375;
   /// \f$\ln{10}\f$
   const float NOT_NECESSARILY_USED ln10 = (float)2.3025850929940456840179914546843642076011014886287729760333279009675726096773524802359972050895982983;
   /// \f$e\f$
   const float NOT_NECESSARILY_USED euler = (float)2.7182818284590452353602874713526624977572470936999595749669676277240766303535475945713821785251664274;
   /// \f$\pi\f$
   const float NOT_NECESSARILY_USED pi = (float)3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679;
   /// \f$e^2\f$
   const float NOT_NECESSARILY_USED euler2 = (float)7.3890560989306502272304274605750078131803155705518473240871278225225737960790577633843124850791217948;
   /// A very small epsilon value to use in floating point equality comparisons.
   const float NOT_NECESSARILY_USED c_eps = (float)1e-5f;
   /// The floating point representation for +\f$\inf\f$.
   const float NOT_NECESSARILY_USED inf = FLOAT_INF;
   /// The floating point representation for -\f$\inf\f$.
   const float NOT_NECESSARILY_USED negInf = -FLOAT_INF;
   /// Represents a floating-point not-a-number. \note Never compare a float against nan, use IsFinite() instead!
   const float NOT_NECESSARILY_USED nan = FLOAT_NAN;
   /// Stores the largest positive non-infinite value for a float.
   const float NOT_NECESSARILY_USED floatMax = FLT_MAX;
   /// Stores the largest negative non-infinite value for a float.
   const float NOT_NECESSARILY_USED floatMin = -FLT_MAX;

   /// Integral base to an integral power.
   template<u32 Base, u32 Power>
   class PowT
   {
   public:
	   enum { val = Base * PowT<Base, Power - 1>::val };
   };

   /** @cond FULL */
   /*
   /// End recursion for Base^1.
   template<u32 Base>
   class PowT<Base, 1>
   {
   public:
	   enum { val = Base };
   };
   /// @endcond

   /// Factorial<N> unfolds to N!.
   template<int N>
   class FactorialT
   {
   public:
	   enum { val = N * FactorialT<N - 1>::val };
   };

   /** @cond FULL */
   /*
   /// Specialize 0! = 1 to end factorial recursion.
   template<>
   class FactorialT<0>
   {
   public:
	   enum { val = 1 };
   };
   /// @endcond

   /// Combinatorial<N, K> unfolds to (N nCr K).
   template<int N, int K>
   class CombinatorialT
   {
   public:
	   enum { val = CombinatorialT<N - 1, K - 1>::val + CombinatorialT<N - 1, K>::val };
   };

   /** @cond FULL */
   /*
   /// Specialize (N nCr 0) = 1 to end recursion.
   template<int N>
   class CombinatorialT<N, 0>
   {
   public:
	   enum { val = 1 };
   };

   /// Specialize (N nCr N) = 1 to end recursion.
   template<int N>
   class CombinatorialT<N, N>
   {
   public:
	   enum { val = 1 };
   };
   /// @endcond

   MATH_END_NAMESPACE
   */
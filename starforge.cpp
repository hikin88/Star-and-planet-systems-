#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

#if defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_IOS)
#define STARFORGE_MOBILE 1
#else
#define STARFORGE_MOBILE 0
#endif

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr double LSUN = 3.828e26;
constexpr double RSUN = 6.957e8;
constexpr double GCONST = 6.6743e-11;
constexpr double GM_SUN = 1.3271244e20;
constexpr double MSUN = GM_SUN / GCONST;
constexpr double SIGMA_SB = 5.670374419e-8;
constexpr double TSUN = 5772.0;
constexpr double AU_M = 1.495978707e11;
constexpr double AU_PER_RSUN = RSUN / AU_M;
constexpr double MEARTH = 5.9722e24;
constexpr double REARTH = 6.371e6;
constexpr double MSUN_PER_ME = MEARTH / MSUN;
constexpr double ME_PER_ML = 7.342e22 / MEARTH;
constexpr double RE_PER_RL = 1737.4e3 / REARTH;
constexpr double AU_PER_MM = 1e6 / AU_M;
constexpr double AU_PER_RE = REARTH / AU_M;
constexpr double G_AU = 4.0 * PI * PI;
constexpr double C_AU = 63241.077;
constexpr double HILL_STABLE = 0.4895;
constexpr double RADIUS_GAP = 1.75;
constexpr size_t MAX_PLANETS = 12;
constexpr size_t MAX_SYS_NAME = 20;
constexpr int MARGIN_TOP = 10;
constexpr int MARGIN_BOTTOM = 8;
constexpr double R_GAS = 8.314462618;
constexpr double G_EARTH = 9.80665;
constexpr double V_ESC_EARTH = 11.186;
constexpr double SHORE_S0 = 6.0;
constexpr double PBAR_MIN = 1e-4, PBAR_MAX = 500.0;

const double T0_AU = std::pow(LSUN / (16.0 * PI * SIGMA_SB * AU_M * AU_M), 0.25);

constexpr double M_MIN = 0.08, M_MAX = 300.0;
constexpr double L_MIN = 1e-5, L_MAX = 1e7;
constexpr double R_MIN = 0.08, R_MAX = 1500.0;
constexpr double T_MIN = 2000.0, T_MAX = 60000.0;

const int SPEEDS[] = {1, 2, 4, 8, 16, 32, 64};
constexpr int N_SPEEDS = (int)(sizeof(SPEEDS) / sizeof(SPEEDS[0]));

enum Lang { LANG_EN = 0, LANG_RU = 1, LANG_COUNT };
int curLang = LANG_EN;

enum Str {
    S_KIND_GASG,
    S_KIND_ICEG,
    S_KIND_ROCKY,
    S_MOON_ICY,
    S_MOON_ROCKY,
    S_ST_MS,
    S_ST_SUB,
    S_ST_GIANT,
    S_ST_BRIGHT,
    S_ST_SUPER,
    S_FATE_HE,
    S_FATE_CO,
    S_FATE_NS,
    S_FATE_BH,
    S_W_ICE_THIN,
    S_W_VAP_THIN,
    S_W_SUPER,
    S_W_FROZEN,
    S_W_LIQ,
    S_W_STEAM,
    S_MP_DOUBLE,
    S_MP_DENS,
    S_MP_INSIDE,
    S_MP_ROCHE,
    S_MP_STABLE,
    S_PF_EMPTY,
    S_PF_COMMA,
    S_PF_SPACE,
    S_PF_LETTER,
    S_PF_CHAR,
    S_PF_INVALID,
    S_PF_MALFORMED,
    S_PF_RANGE,
    S_PF_NEG0,
    S_PF_NEG,
    S_PF_ZERO,
    S_V_M_LOW,
    S_V_M_HIGH,
    S_V_L_LOW,
    S_V_L_HIGH,
    S_V_R_LOW,
    S_V_R_HIGH,
    S_V_R_SMALL,
    S_V_EDD,
    S_V_T_HIGH,
    S_V_T_LOW,
    S_NM_EMPTY,
    S_NM_CHAR,
    S_NM_FIRST,
    S_NM_DUP_P,
    S_NM_DUP_M,
    S_NM_DUP_S,
    S_P_MASS,
    S_P_RAD,
    S_P_DIST,
    S_ALB,
    S_P_MIN_STAR,
    S_P_MAX_LT,
    S_P_ECC,
    S_DENS_PL,
    S_PR_MASS,
    S_PR_RAD,
    S_PR_DIST,
    S_PR_SL,
    S_PR_SM,
    S_PR_CLOSE,
    S_MO_MASS,
    S_MO_RAD,
    S_MO_DIST,
    S_MO_MAX_LT,
    S_MO_ECC,
    S_FM_MYR,
    S_FM_GYR0,
    S_FM_GYR2,
    S_FM_ARCSEC,
    S_FM_DEG,
    S_SUM_PL,
    S_SUM_ST,
    S_N_REGEN,
    S_N_LIMIT_M,
    S_N_LIMIT_P,
    S_N_NOROOM_M,
    S_N_NOROOM_P,
    S_N_ADDED_M,
    S_N_ADDED_P,
    S_N_SELDEL_M,
    S_N_SELDEL_P,
    S_N_SELATM_M,
    S_N_SELATM_P,
    S_N_REMOVED,
    S_N_EDITING,
    S_N_DELETED,
    S_N_WRITE_FAIL,
    S_N_SAVED,
    S_N_PRESSURE,
    S_N_AIRLESS,
    S_N_ATMSET,
    S_N_SPEED,
    S_N_MODEL,
    S_N_CRASH_M,
    S_N_CRASH_P,
    S_N_LEFT_M,
    S_N_EJECT_P,
    S_ERR_HDR,
    S_MD_KEPLER,
    S_MD_NEWTON,
    S_MD_1PN,
    S_MD_1PN4,
    S_MD_1PN6,
    S_FN_MASS,
    S_FN_LUM,
    S_FN_RAD,
    S_FN_PNAME,
    S_FN_PMASS,
    S_FN_PRAD,
    S_FN_MIN,
    S_FN_MAX,
    S_FN_ALB,
    S_FN_SYS,
    S_TP_MASS,
    S_TP_RAD,
    S_TP_DIST,
    S_PX_NAME,
    S_PX_L,
    S_PX_M,
    S_MF_NAME,
    S_MF_MASS,
    S_MF_RAD,
    S_MF_MIN,
    S_MF_MAX,
    S_MF_ALB,
    S_FN_PRESS,
    S_PL_NAME,
    S_PL_MASS,
    S_PL_RAD,
    S_PL_MIN,
    S_PL_MAX,
    S_PL_ALB,
    S_PL_MASSM,
    S_PL_RADM,
    S_PL_MINM,
    S_PL_MAXM,
    S_PRL_L,
    S_PRL_M,
    S_B_BUILD,
    S_B_SUN,
    S_B_PAUSE,
    S_B_NEW,
    S_B_ADD,
    S_B_DEL,
    S_B_SPEED,
    S_B_MODE,
    S_B_GUIDE,
    S_B_SAVE,
    S_B_ATM,
    S_B_MENU,
    S_B_RESET,
    S_B_PLAY,
    S_M_SUB,
    S_M_NEW_ST,
    S_M_MY_ST,
    S_M_NEW_PL,
    S_M_MY_PL,
    S_M_FOOT_MOB,
    S_M_FOOT_PC,
    S_L_TITLE_PL,
    S_L_TITLE_ST,
    S_BACK,
    S_L_EMPTY_PL,
    S_L_EMPTY_ST,
    S_L_EDIT,
    S_L_SURE,
    S_L_DEL,
    S_L_HINT,
    S_S_TITLE_PL,
    S_S_TITLE_ST,
    S_S_PROMPT,
    S_S_SAVE,
    S_S_CANCEL,
    S_S_HINT_OVR,
    S_S_HINT_NEW,
    S_S_ALLOWED,
    S_A_TITLE,
    S_A_APPLY,
    S_A_INFO,
    S_G_NONE,
    S_G_N2O2,
    S_G_CO2,
    S_G_N2CH4,
    S_G_H2HE,
    S_PS_MARS,
    S_PS_EARTH,
    S_PS_TITAN,
    S_PS_VENUS,
    S_A_PL_ENV,
    S_A_PL_NONE,
    S_A_PL_EDIT,
    S_A_ENV,
    S_A_SCALEH,
    S_A_SCALEH_TEQ,
    S_A_NOTE_ENV,
    S_A_SURFT,
    S_A_NOTE_AIRLESS,
    S_A_ERR,
    S_A_ERRMSG,
    S_A_VT_OK,
    S_A_VT_MARG,
    S_A_VT_LOST,
    S_A_TEQ_NOATM,
    S_A_IRTAU,
    S_A_TAU_VAL,
    S_A_SCALEH_VAL,
    S_A_MASS,
    S_A_MASSV_P,
    S_A_MASSV_M,
    S_A_WATER,
    S_A_ESC,
    S_A_ESCV,
    S_A_NOTE_OK,
    S_A_NOTE_MARG,
    S_A_NOTE_LOST_P,
    S_A_NOTE_LOST_M,
    S_A_NOTE_HOT,
    S_GP_TITLE,
    S_GP_PLANET,
    S_GP_MOONS,
    S_GP_STARS,
    S_GP_PLANETS,
    S_GP_UP,
    S_GP_DOWN,
    S_T_PLANETARY,
    S_T_SYSTEM,
    S_T_SUB_PL,
    S_T_SUB_ST,
    S_R_CLASS,
    S_R_TYPE,
    S_R_LUM,
    S_R_RADIUS,
    S_R_MASS,
    S_R_DENS,
    S_R_TCORE,
    S_R_MSLIFE,
    S_R_PEAK,
    S_R_HZ,
    S_R_SNOW,
    S_R_FATE,
    S_R_PLANETS,
    S_R_GRAV,
    S_R_HILL,
    S_R_STABLE,
    S_R_ROCHE,
    S_R_ROCHER,
    S_R_MOONS,
    S_R_PERIOD,
    S_R_ORBIT,
    S_R_DPERI,
    S_R_YEAR,
    S_R_ATMOS,
    S_V_AIRLESS,
    S_V_ENV,
    S_V_ATM,
    S_V_INHZ,
    S_FM_W,
    S_FM_KM_E,
    S_FM_KG_E,
    S_FM_GCM3_3G,
    S_FM_CGS,
    S_FM_KMS_1,
    S_V_NA_EVOLVED,
    S_V_GT_LIFE,
    S_FM_MAG,
    S_FM_NM,
    S_V_UV,
    S_V_IR,
    S_V_VISIBLE,
    S_FM_HZ,
    S_FM_AU_2,
    S_FM_INHZ_CNT,
    S_FM_GCM3_2,
    S_FM_G_2,
    S_FM_KMS_2,
    S_FM_MM_0,
    S_FM_G_3,
    S_FM_KMS_3,
    S_FM_DAYS_3,
    S_FM_ORB_MM,
    S_FM_DAYS_1,
    S_FM_YR_2,
    S_FM_ORB_AU,
    S_V_T_D,
    S_V_T_YR,
    S_V_WOB_KM,
    S_V_WOB_RS,
    S_V_PAUSED,
    S_V_SPEED,
    S_V_ROCHE,
    S_V_STABLE,
    S_V_LOGS,
    S_V_HZ,
    S_V_SNOW,
    S_V_LOGO,
    S_H_TAP,
    S_H_TAP_MOON,
    S_H_TAP_PL,
    S_H_BTNS,
    S_H_MOONLIM,
    S_H_LIMITS,
    S_H_KEYS,
    S_COUNT
};

const char* const STRINGS[][LANG_COUNT] = {
      { "Gas giant", "Газовый гигант" },
      { "Neptune-like", "Тип Нептуна" },
      { "Rocky", "Каменная" },
      { "Icy moon", "Ледяная луна" },
      { "Rocky moon", "Каменная луна" },
      { "Main sequence", "Гл. последоват." },
      { "Subgiant", "Субгигант" },
      { "Giant", "Гигант" },
      { "Bright giant", "Яркий гигант" },
      { "Supergiant", "Сверхгигант" },
      { "He white dwarf", "Гелиевый бел. карлик" },
      { "C/O white dwarf", "С/О белый карлик" },
      { "Neutron star (SN II)", "Нейтр. звезда (СН II)" },
      { "Black hole (SN/GRB)", "Чёрная дыра (СН/ГВ)" },
      { "ice or vapour only (too thin)", "лёд или пар (слишком разрежено)" },
      { "vapour only (too thin)", "только пар (слишком разрежено)" },
      { "supercritical (no liquid)", "сверхкритическое (без жидкости)" },
      { "frozen (ice)", "замёрзла (лёд)" },
      { "liquid water possible", "возможна жидкая вода" },
      { "too hot (steam)", "слишком жарко (пар)" },
      { "moon mass %.3g ME is more than 10%% of the planet's mass (%.3g ME): that is a double planet, not a moon.", "масса луны %.3g ME больше 10%% массы планеты (%.3g ME): это двойная планета, а не луна." },
      { "mass and radius give a density of %.3g g/cm3, outside the plausible range 0.3..12 for a moon. Change the radius or the mass.", "масса и радиус дают плотность %.3g г/см3 вне правдоподобного для луны диапазона 0.3..12. Измените радиус или массу." },
      { "min distance %.4g Mm is inside or touching the planet (radius %.4g Mm). It must exceed %.4g Mm.", "мин. расстояние %.4g Мм внутри планеты или касается её (радиус %.4g Мм). Оно должно быть больше %.4g Мм." },
      { "min distance %.4g Mm is inside the rigid-body Roche limit (%.4g Mm for this moon's density): even a solid moon would be torn apart.", "мин. расстояние %.4g Мм внутри предела Роша для твёрдого тела (%.4g Мм для плотности этой луны): даже твёрдая луна была бы разорвана." },
      { "max distance %.4g Mm is beyond the stable zone (0.49 Hill radius = %.4g Mm): the star would pull the moon away.", "макс. расстояние %.4g Мм за зоной устойчивости (0.49 радиуса Хилла = %.4g Мм): звезда оторвала бы луну." },
      { "the field is empty. Enter a number, e.g. 1 or 0.45 or 2.5e3.", "поле пусто. Введите число, например 1 или 0.45 или 2.5e3." },
      { "comma ',' is not allowed. Use '.' as the decimal separator (for example 1.5).", "запятая ',' не допускается. Используйте '.' как десятичный разделитель (например 1.5)." },
      { "space inside the number. Remove it.", "пробел внутри числа. Уберите его." },
      { "'%c' is a letter: wrong data type, a number is expected.", "'%c' - буква: неверный тип данных, ожидается число." },
      { "character '%c' cannot be part of a number.", "символ '%c' не может входить в число." },
      { "this is not a valid number.", "это не число." },
      { "unexpected '%c': malformed number (extra '.', 'e' or sign?).", "неожиданный '%c': неверная запись числа (лишняя '.', 'e' или знак?)." },
      { "the number is outside the representable range.", "число вне допустимого диапазона представления." },
      { "negative value. The value must be 0 or greater.", "отрицательное значение. Значение должно быть 0 или больше." },
      { "negative value. The value must be greater than 0.", "отрицательное значение. Значение должно быть больше 0." },
      { "zero is not allowed. The value must be greater than 0.", "ноль не допускается. Значение должно быть больше 0." },
      { "M=%g Msun is below %g Msun: hydrogen fusion cannot start (brown dwarf or planet).", "M=%g Msun меньше %g Msun: горение водорода не начнётся (коричневый карлик или планета)." },
      { "M=%g Msun is above %g Msun, the tentative upper mass limit of stars (the most massive known stars, in R136, were born with up to ~300 Msun).", "M=%g Msun больше %g Msun - предполагаемого верхнего предела масс звёзд (самые массивные известные звёзды в R136 родились с массой до ~300 Msun)." },
      { "L=%g Lsun is below %g Lsun: dimmer than any known hydrogen-burning star.", "L=%g Lsun меньше %g Lsun: тусклее любой известной звезды, горящей водородом." },
      { "L=%g Lsun is above %g Lsun: brighter than any known star.", "L=%g Lsun больше %g Lsun: ярче любой известной звезды." },
      { "R=%g Rsun is below %g Rsun: only degenerate remnants (white dwarfs, neutron stars) are that small. Not supported.", "R=%g Rsun меньше %g Rsun: так малы только вырожденные остатки (белые карлики, нейтронные звёзды). Не поддерживается." },
      { "R=%g Rsun is above %g Rsun, the upper limit of this model (larger than almost all measured stars).", "R=%g Rsun больше %g Rsun - верхнего предела модели (больше почти всех измеренных звёзд)." },
      { "R=%g Rsun is too small for M=%g Msun: hydrogen-burning stars of this mass have R >= %.3g Rsun. Smaller means a degenerate remnant (unsupported).", "R=%g Rsun слишком мал для M=%g Msun: у звёзд такой массы, горящих водородом, R >= %.3g Rsun. Меньше - вырожденный остаток (не поддерживается)." },
      { "L=%g Lsun exceeds the Eddington limit (about %.3g Lsun for M=%g Msun): radiation pressure would blow the star apart. Lower L or raise M.", "L=%g Lsun превышает предел Эддингтона (около %.3g Lsun при M=%g Msun): давление излучения разорвало бы звезду. Уменьшите L или увеличьте M." },
      { "invalid L/R ratio: Teff=%.0f K is above %.0f K. R is too small for L=%g Lsun (or L is too large).", "неверное отношение L/R: Teff=%.0f K выше %.0f K. R слишком мал для L=%g Lsun (или L слишком велика)." },
      { "invalid L/R ratio: Teff=%.0f K is below %.0f K. R is too large for L=%g Lsun (or L is too small).", "неверное отношение L/R: Teff=%.0f K ниже %.0f K. R слишком велик для L=%g Lsun (или L слишком мала)." },
      { "the name is empty. Enter 1-%d characters.", "имя пусто. Введите 1-%d символов." },
      { "character '%c' is not allowed in a name. Use letters, digits, space and - _ . '", "символ '%c' не допускается в имени. Используйте латинские буквы, цифры, пробел и - _ . '" },
      { "the first character must be a letter or a digit.", "первый символ должен быть буквой или цифрой." },
      { "another planet already has this name. Choose a different one.", "у другой планеты уже есть такое имя. Выберите другое." },
      { "another moon already has this name. Choose a different one.", "у другой луны уже есть такое имя. Выберите другое." },
      { "a saved system with this name already exists. Choose another name, or open that system from the list of saved systems.", "система с таким именем уже сохранена. Выберите другое имя или откройте ту систему из списка сохранённых." },
      { "mass %g Earth masses is outside 1e-4..4000 (above that it is a brown dwarf, not a planet).", "масса %g масс Земли вне диапазона 1e-4..4000 (выше - коричневый карлик, а не планета)." },
      { "radius %g Earth radii is outside the allowed range 0.05..25.", "радиус %g радиусов Земли вне допустимого диапазона 0.05..25." },
      { "distance %g AU is outside the allowed range 0.001..100000 AU.", "расстояние %g а.е. вне допустимого диапазона 0.001..100000 а.е." },
      { "albedo %g is too high: it must be between 0 and 0.99.", "альбедо %g слишком велико: оно должно быть от 0 до 0.99." },
      { "min distance %g AU is inside or touching the star (star radius %.4g AU). It must be at least %.4g AU.", "мин. расстояние %g а.е. внутри звезды или касается её (радиус звезды %.4g а.е.). Оно должно быть не меньше %.4g а.е." },
      { "max distance %g AU is smaller than min distance %g AU. The max distance must be >= the min distance.", "макс. расстояние %g а.е. меньше минимального %g а.е. Максимальное должно быть >= минимального." },
      { "orbit is too eccentric (e>0.95): max distance must be at most 39 x min distance (%.4g AU).", "орбита слишком вытянута (e>0.95): макс. расстояние не больше 39 x мин. расстояния (%.4g а.е.)." },
      { "mass and radius give a density of %.3g g/cm3, outside the plausible range 0.1..30. Change the radius or the mass.", "масса и радиус дают плотность %.3g г/см3 вне правдоподобного диапазона 0.1..30. Измените радиус или массу." },
      { "mass %g Earth masses is outside 0.05..4000 (above that it is a brown dwarf, not a planet).", "масса %g масс Земли вне диапазона 0.05..4000 (выше - коричневый карлик, а не планета)." },
      { "radius %g Earth radii is outside the allowed range 0.1..25.", "радиус %g радиусов Земли вне допустимого диапазона 0.1..25." },
      { "distance %g AU is outside the allowed range 0.01..100000 AU.", "расстояние %g а.е. вне допустимого диапазона 0.01..100000 а.е." },
      { "star luminosity %g Lsun is outside the allowed range %g..%g.", "светимость звезды %g Lsun вне допустимого диапазона %g..%g." },
      { "star mass %g Msun is outside the allowed range %g..%g.", "масса звезды %g Msun вне допустимого диапазона %g..%g." },
      { "too close to the star: the stable zone for moons (0.49 Hill radius = %.4g Mm) would lie inside the Roche limit (%.4g Mm).", "слишком близко к звезде: зона устойчивости для лун (0.49 радиуса Хилла = %.4g Мм) оказалась бы внутри предела Роша (%.4g Мм)." },
      { "mass %g lunar masses is outside the allowed range 1e-5..100.", "масса %g масс Луны вне допустимого диапазона 1e-5..100." },
      { "radius %g lunar radii is outside the allowed range 0.01..5.", "радиус %g радиусов Луны вне допустимого диапазона 0.01..5." },
      { "distance %g Mm is outside the allowed range 1..10000000 Mm.", "расстояние %g Мм вне допустимого диапазона 1..10000000 Мм." },
      { "max distance %g Mm is smaller than min distance %g Mm. The max distance must be >= the min distance.", "макс. расстояние %g Мм меньше минимального %g Мм. Максимальное должно быть >= минимального." },
      { "orbit is too eccentric (e>0.95): max distance must be at most 39 x min distance (%.4g Mm).", "орбита слишком вытянута (e>0.95): макс. расстояние не больше 39 x мин. расстояния (%.4g Мм)." },
      { "%.2f Myr", "%.2f млн лет" },
      { "%.0f Gyr", "%.0f млрд лет" },
      { "%.2f Gyr", "%.2f млрд лет" },
      { "%+.3g arcsec", "%+.3g угл. сек." },
      { "%+.3g deg", "%+.3g град." },
      { "%s  %.4gME %.3gRE  %dmoons", "%s  %.4gME %.3gRE  лун: %d" },
      { "%s  M=%.3g L=%.3g R=%.3g  %dpl", "%s  M=%.3g L=%.3g R=%.3g  пл: %d" },
      { "The old moons are impossible around this planet: moons regenerated.", "Прежние луны невозможны у этой планеты: луны созданы заново." },
      { "Limit reached: %d moons per system.", "Достигнут предел: %d лун в системе." },
      { "Limit reached: %d planets per system.", "Достигнут предел: %d планет в системе." },
      { "No room for another moon between the Roche limit and the stable zone.", "Нет места для ещё одной луны между пределом Роша и зоной устойчивости." },
      { "No room for another orbit around this star.", "Нет места для ещё одной орбиты вокруг этой звезды." },
      { "Moon added. Edit its name and parameters below.", "Луна добавлена. Измените её имя и параметры ниже." },
      { "Planet added. Edit its name and parameters below.", "Планета добавлена. Измените её имя и параметры ниже." },
      { "Select a moon first (tap it or its orbit), then press DEL.", "Сначала выберите луну (коснитесь её или её орбиты), затем нажмите УДАЛ." },
      { "Select a planet first (tap it or its orbit), then press DEL.", "Сначала выберите планету (коснитесь её или её орбиты), затем нажмите УДАЛ." },
      { "Select a moon first (tap it or its orbit), then press ATM.", "Сначала выберите луну (коснитесь её или её орбиты), затем нажмите АТМ." },
      { "Select a planet first (tap it or its orbit), then press ATM.", "Сначала выберите планету (коснитесь её или её орбиты), затем нажмите АТМ." },
      { "Removed '%s'.", "Удалено: '%s'." },
      { "Editing '%s'. Press SAVE to store changes.", "Правка '%s'. Нажмите СОХР, чтобы сохранить изменения." },
      { "Deleted '%s'.", "Удалено: '%s'." },
      { "Could not write the save file!", "Не удалось записать файл сохранения!" },
      { "Saved '%s'.", "Сохранено: '%s'." },
      { "pressure %g bar is outside the allowed range %g..%g bar.", "давление %g бар вне допустимого диапазона %g..%g бар." },
      { "'%s' is now airless.", "'%s' теперь без атмосферы." },
      { "'%s': %s, %.3g bar.", "'%s': %s, %.3g бар." },
      { "Time speed x%d", "Скорость времени x%d" },
      { "Motion model: %s", "Модель движения: %s" },
      { "Moon '%s' crashed into the planet.", "Луна '%s' упала на планету." },
      { "Planet '%s' fell into the star.", "Планета '%s' упала на звезду." },
      { "Moon '%s' left the Hill sphere.", "Луна '%s' покинула сферу Хилла." },
      { "Planet '%s' was ejected.", "Планета '%s' выброшена." },
      { "ERROR field %d (%s) pos %d", "ОШИБКА поле %d (%s) поз. %d" },
      { "Kepler", "Кеплер" },
      { "Newton", "Ньютон" },
      { "Newton + 1PN", "Ньютон + 1PN" },
      { "Newton + 1PN x1e4", "Ньютон + 1PN x1e4" },
      { "Newton + 1PN x1e6", "Ньютон + 1PN x1e6" },
      { "Mass M/Msun", "Масса M/Msun" },
      { "Luminosity L/Lsun", "Светимость L/Lsun" },
      { "Radius R/Rsun", "Радиус R/Rsun" },
      { "Planet name", "Имя планеты" },
      { "Planet mass [ME]", "Масса планеты [ME]" },
      { "Planet radius [RE]", "Радиус планеты [RE]" },
      { "Min distance [AU]", "Мин. расстояние [а.е.]" },
      { "Max distance [AU]", "Макс. расстояние [а.е.]" },
      { "Albedo", "Альбедо" },
      { "System name", "Название системы" },
      { "Primary mass [ME]", "Масса планеты [ME]" },
      { "Primary radius [RE]", "Радиус планеты [RE]" },
      { "Distance to star [AU]", "Расстояние до звезды [а.е.]" },
      { "Primary name", "Имя планеты" },
      { "Star luminosity [Lsun]", "Светимость звезды [Lsun]" },
      { "Star mass [Msun]", "Масса звезды [Msun]" },
      { "Moon name", "Имя луны" },
      { "Moon mass [ML]", "Масса луны [ML]" },
      { "Moon radius [RL]", "Радиус луны [RL]" },
      { "Min distance [Mm]", "Мин. расстояние [Мм]" },
      { "Max distance [Mm]", "Макс. расстояние [Мм]" },
      { "Albedo", "Альбедо" },
      { "Surface pressure [bar]", "Давление у поверхности [бар]" },
      { "Name", "Имя" },
      { "Mass[ME]", "Масса[ME]" },
      { "Rad [RE]", "Рад. [RE]" },
      { "Min [AU]", "Мин [а.е.]" },
      { "Max [AU]", "Макс[а.е.]" },
      { "Albedo", "Альбедо" },
      { "Mass[ML]", "Масса[ML]" },
      { "Rad [RL]", "Рад. [RL]" },
      { "Min [Mm]", "Мин [Мм]" },
      { "Max [Mm]", "Макс [Мм]" },
      { "L [Lsun]", "L [Lsun]" },
      { "M [Msun]", "M [Msun]" },
      { "BUILD", "ЗАДАТЬ" },
      { "SUN", "СОЛНЦЕ" },
      { "PAUSE", "ПАУЗА" },
      { "NEW", "НОВАЯ" },
      { "ADD", "ДОБАВ" },
      { "DEL", "УДАЛ" },
      { "SPEED", "СКОР" },
      { "MODE", "РЕЖИМ" },
      { "GUIDE", "СПРАВ" },
      { "SAVE", "СОХР" },
      { "ATM", "АТМ" },
      { "MENU", "МЕНЮ" },
      { "RESET", "СБРОС" },
      { "PLAY", "ПУСК" },
      { "retro star-system simulator", "ретро-симулятор звёздных систем" },
      { "Create New Star System", "Создать звёздную систему" },
      { "My Star Systems (%d)", "Мои звёздные системы (%d)" },
      { "Create New Planetary System", "Создать планетную систему" },
      { "My Planetary Systems (%d)", "Мои планетные системы (%d)" },
      { "Tap a button", "Нажмите кнопку" },
      { "ENTER: new star system   ESC: quit", "ENTER: новая звёздная система   ESC: выход" },
      { "MY PLANETARY SYSTEMS", "МОИ ПЛАНЕТНЫЕ СИСТЕМЫ" },
      { "MY STAR SYSTEMS", "МОИ ЗВЁЗДНЫЕ СИСТЕМЫ" },
      { "BACK", "НАЗАД" },
      { "No saved planetary systems yet. Create a new planetary system, edit it and press SAVE.", "Сохранённых планетных систем пока нет. Создайте новую планетную систему, измените её и нажмите СОХР." },
      { "No saved systems yet. Create a new star system, edit it and press SAVE.", "Сохранённых систем пока нет. Создайте новую звёздную систему, измените её и нажмите СОХР." },
      { "EDIT", "ИЗМЕН" },
      { "SURE?", "ДА?" },
      { "DEL", "УДАЛ" },
      { "EDIT opens a system; DEL twice deletes it.", "ИЗМЕН открывает систему; двойное УДАЛ удаляет её." },
      { "SAVE PLANETARY SYSTEM", "СОХРАНЕНИЕ ПЛАНЕТНОЙ СИСТЕМЫ" },
      { "SAVE STAR SYSTEM", "СОХРАНЕНИЕ ЗВЁЗДНОЙ СИСТЕМЫ" },
      { "System name (1-%d characters):", "Название системы (1-%d символов):" },
      { "SAVE", "СОХРАНИТЬ" },
      { "CANCEL", "ОТМЕНА" },
      { "The same name overwrites '%s'. A new name saves a copy.", "То же имя перезапишет '%s'. Новое имя сохранит копию." },
      { "Choose a name for the new system.", "Выберите название для новой системы." },
      { "Allowed: letters, digits, space and - _ . '", "Допустимо: латинские буквы, цифры, пробел и - _ . '" },
      { "ATMOSPHERE: ", "АТМОСФЕРА: " },
      { "APPLY", "ПРИНЯТЬ" },
      { "g %.2f m/s2  Vesc %.1f km/s  flux %.3g SE", "g %.2f м/с2  Vesc %.1f км/с  поток %.3g SE" },
      { "None / airless", "Нет / безвоздушное" },
      { "N2 + O2 (Earth-like)", "N2 + O2 (как у Земли)" },
      { "CO2 (Venus, Mars)", "CO2 (Венера, Марс)" },
      { "N2 + CH4 (Titan-like)", "N2 + CH4 (как у Титана)" },
      { "H2 + He (primordial)", "H2 + He (первичная)" },
      { "Mars-like", "Как Марс" },
      { "Earth-like", "Как Земля" },
      { "Titan-like", "Как Титан" },
      { "Venus-like", "Как Венера" },
      { "Pressure at the 1-bar level (no surface):", "Давление на уровне 1 бар (нет поверхности):" },
      { "Pressure (not used without an atmosphere):", "Давление (не используется без атмосферы):" },
      { "Surface pressure [bar], %g-%g:", "Давление у поверхности [бар], %g-%g:" },
      { "H2/He envelope, no solid surface", "оболочка H2/He, без поверхности" },
      { "Scale H:", "Выс. H:" },
      { "%.1f km (at Teq)", "%.1f км (при Teq)" },
      { "Giants keep their primordial H2/He, so the gas is locked here. The pressure is quoted at the 1-bar level.", "Гиганты сохраняют первичную оболочку H2/He, поэтому газ здесь заблокирован. Давление указано на уровне 1 бар." },
      { "Surf T:", "T пов.:" },
      { "Airless: no greenhouse and no heat transport, so the dayside is far hotter and the night side far colder than Teq. Pick a gas to add an atmosphere.", "Без атмосферы: нет парникового эффекта и переноса тепла, поэтому дневная сторона намного горячее, а ночная намного холоднее Teq. Выберите газ, чтобы добавить атмосферу." },
      { "Error:", "Ошибка:" },
      { "enter a pressure of %g-%g bar", "введите давление %g-%g бар" },
      { "STABLE", "УСТОЙЧИВО" },
      { "MARGINAL", "НА ГРАНИ" },
      { "LOST", "ПОТЕРЯНА" },
      { "%.0f K without atmosphere", "%.0f K без атмосферы" },
      { "IR tau:", "ИК tau:" },
      { "%.3g (greenhouse depth)", "%.3g (парниковая толща)" },
      { "%.1f km", "%.1f км" },
      { "Atm mass:", "М атм.:" },
      { "%.2e kg = %.1e of planet", "%.2e кг = %.1e массы" },
      { "%.2e kg = %.1e of moon", "%.2e кг = %.1e массы" },
      { "Water:", "Вода:" },
      { "Escape:", "Утечка:" },
      { "%s (loss index %.2g)", "%s (индекс потерь %.2g)" },
      { "The escape velocity is high enough for the flux received: the gas should last for billions of years.", "Скорость убегания достаточна для получаемого потока: газ должен продержаться миллиарды лет." },
      { "Slow loss: only a thin atmosphere survives, and it may need resupply (volcanoes, comets).", "Медленная утечка: выживает лишь тонкая атмосфера, и ей может требоваться пополнение (вулканы, кометы)." },
      { "This planet is too small or too irradiated to hold this gas for long (compare the Moon and Mercury): the atmosphere would be stripped away.", "Эта планета слишком мала или слишком облучена, чтобы долго удерживать этот газ (сравните Луну и Меркурий): атмосфера была бы сорвана." },
      { "This moon is too small or too irradiated to hold this gas for long (compare the Moon and Mercury): the atmosphere would be stripped away.", "Эта луна слишком мала или слишком облучена, чтобы долго удерживать этот газ (сравните Луну и Меркурий): атмосфера была бы сорвана." },
      { " The surface is above about 1400 K: rock would melt.", " Поверхность горячее примерно 1400 K: порода плавилась бы." },
      { "REFERENCE GUIDE", "СПРАВОЧНИК" },
      { "PLANET", "ПЛАНЕТА" },
      { "MOONS", "ЛУНЫ" },
      { "STARS", "ЗВЁЗДЫ" },
      { "PLANETS", "ПЛАНЕТЫ" },
      { "UP", "ВВЕРХ" },
      { "DOWN", "ВНИЗ" },
      { "Planetary: ", "Планетная: " },
      { "System: ", "Система: " },
      { "values in Earth / lunar units", "значения в земных / лунных ед." },
      { "values relative to the Sun", "значения относит. Солнца" },
      { "Class:", "Класс:" },
      { "Type:", "Тип:" },
      { "Lum:", "Светим:" },
      { "Radius:", "Радиус:" },
      { "Mass:", "Масса:" },
      { "Density:", "Плотн.:" },
      { "Tcore~:", "Tядра~:" },
      { "MS life:", "Жизнь:" },
      { "Peak:", "Пик:" },
      { "HZ:", "ОЗ:" },
      { "Snow:", "Л.снега:" },
      { "Fate:", "Судьба:" },
      { "Planets:", "Планеты:" },
      { "Gravity:", "Гравит.:" },
      { "Hill R:", "R Хилла:" },
      { "Stable:", "Устойч.:" },
      { "Roche:", "Роша:" },
      { "Roche r:", "Роша тв:" },
      { "Moons:", "Луны:" },
      { "Period:", "Период:" },
      { "Orbit:", "Орбита:" },
      { "Dperi:", "Dпери:" },
      { "Year:", "Год:" },
      { "Atmos:", "Атмос.:" },
      { "none (airless)", "нет (вакуум)" },
      { "H2/He envelope", "оболочка H2/He" },
      { "%s %.3g bar%s", "%s %.3g бар%s" },
      { ", in HZ", ", в ОЗ" },
      { "%.3e W", "%.3e Вт" },
      { "%.3e km", "%.3e км" },
      { "%.3e kg", "%.3e кг" },
      { "%.3g g/cm3", "%.3g г/см3" },
      { "%.2f (cgs)", "%.2f (СГС)" },
      { "%.1f km/s", "%.1f км/с" },
      { "n/a (evolved)", "нет (проэвол.)" },
      { "> 13.8 Gyr", "> 13.8 млрд лет" },
      { "%.2f mag", "%.2f зв.вел." },
      { "%.0f nm %s", "%.0f нм %s" },
      { "UV", "УФ" },
      { "IR", "ИК" },
      { "visible", "видимый" },
      { "%.2f-%.2f AU%s", "%.2f-%.2f а.е.%s" },
      { "%.2f AU", "%.2f а.е." },
      { "%d (%d in HZ)", "%d (%d в ОЗ)" },
      { "%.2f g/cm3", "%.2f г/см3" },
      { "%.2f m/s2 %.2fg", "%.2f м/с2 %.2fg" },
      { "%.2f km/s", "%.2f км/с" },
      { "%.0f Mm", "%.0f Мм" },
      { "%.3f m/s2 %.3fg", "%.3f м/с2 %.3fg" },
      { "%.3f km/s", "%.3f км/с" },
      { "%.3f days", "%.3f сут" },
      { "e=%.3f a=%.4g Mm", "e=%.3f a=%.4g Мм" },
      { "%.1f days", "%.1f сут" },
      { "%.2f yr", "%.2f лет" },
      { "e=%.3f a=%.4g AU", "e=%.3f a=%.4g а.е." },
      { "t = %.1f d", "t = %.1f сут" },
      { "t = %.2f yr", "t = %.2f лет" },
      { "wobble %.3g km", "колебание %.3g км" },
      { "wobble %.3g Rsun", "колебание %.3g Rsun" },
      { "PAUSED", "ПАУЗА" },
      { "SPEED x%d", "СКОР. x%d" },
      { "ROCHE", "РОША" },
      { "STABLE LIMIT", "ПРЕДЕЛ УСТ." },
      { "log-scale", "лог. шкала" },
      { "HZ", "ОЗ" },
      { "SNOW LINE", "Л.СНЕГА" },
      { "log-scale orbits", "лог. масштаб орбит" },
      { "Tap a field, type, tap BUILD (or ENTER).", "Коснитесь поля, введите значение, нажмите ЗАДАТЬ (или ENTER)." },
      { "Tap a moon or its orbit to edit it; tap empty sky for the planet.", "Коснитесь луны или её орбиты, чтобы изменить её; коснитесь пустого неба для планеты." },
      { "Tap a planet or orbit to edit it; tap empty sky to go back.", "Коснитесь планеты или орбиты, чтобы изменить её; коснитесь пустого неба, чтобы вернуться." },
      { "SAVE stores, MENU leaves, GUIDE explains all, ATM edits the atmosphere.", "СОХР сохраняет, МЕНЮ выходит, СПРАВ объясняет всё, АТМ задаёт атмосферу." },
      { "Moons must orbit between the Roche limit (red) and 0.49 Hill radius (blue ring).", "Луны должны двигаться между пределом Роша (красный) и 0.49 радиуса Хилла (синее кольцо)." },
      { "Star limits: M %g-%g  L %g-%g  R %g-%g  Teff %.0f-%.0f K", "Пределы звезды: M %g-%g  L %g-%g  R %g-%g  Teff %.0f-%.0f K" },
      { "Keys: TAB field  ENTER build  F1 Sun/reset  F2 pause  F3 speed  F4 add  F5 new  F6 del  F7 mode  F8 guide  F9 save  F10 atm", "Клавиши: TAB поле  ENTER задать  F1 Солнце/сброс  F2 пауза  F3 скор.  F4 добав.  F5 новая  F6 удал.  F7 режим  F8 справ.  F9 сохр.  F10 атм." },
};
static_assert(sizeof(STRINGS) / sizeof(STRINGS[0]) == S_COUNT, "string table size");
const char* TR(Str s) { return STRINGS[s][curLang]; }

struct Mode { Str name; bool dyn; double boost; };
const Mode MODES[] = {{S_MD_KEPLER, false, 0}, {S_MD_NEWTON, true, 0}, {S_MD_1PN, true, 1},
                      {S_MD_1PN4, true, 1e4}, {S_MD_1PN6, true, 1e6}};
constexpr int N_MODES = (int)(sizeof(MODES) / sizeof(MODES[0]));

struct Col { Uint8 r, g, b; };

const Col C_PANEL{10, 12, 26};
const Col C_TITLE{255, 200, 60};
const Col C_LABEL{110, 165, 120};
const Col C_VALUE{230, 240, 225};
const Col C_ERR{255, 80, 80};
const Col C_FOCUS{255, 220, 80};
const Col C_BORDER{70, 80, 110};
const Col C_DIM{110, 115, 150};

std::string fmt(const char* f, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, f);
    vsnprintf(buf, sizeof buf, f, ap);
    va_end(ap);
    return buf;
}

Uint32 utf8Next(const char*& p) {
    const unsigned char* s = (const unsigned char*)p;
    Uint32 c = s[0];
    if (c < 0x80) { p += 1; return c; }
    int len = (c >= 0xF0) ? 4 : (c >= 0xE0) ? 3 : (c >= 0xC0) ? 2 : 1;
    for (int i = 1; i < len; ++i) if ((s[i] & 0xC0) != 0x80) { len = 1; break; }
    p += len;
    if (len == 2) return ((c & 0x1F) << 6) | (s[1] & 0x3F);
    return '?';
}

size_t utf8LenC(const char* s) {
    size_t n = 0;
    while (*s) { utf8Next(s); ++n; }
    return n;
}

size_t utf8Len(const std::string& s) { return utf8LenC(s.c_str()); }

const Uint8 CYR_FONT[32][8] = {
    {0x30,0x78,0xCC,0xCC,0xFC,0xCC,0xCC,0x00},
    {0xFE,0xC0,0xC0,0xFC,0xC6,0xC6,0xFC,0x00},
    {0xFC,0x66,0x66,0x7C,0x66,0x66,0xFC,0x00},
    {0xFC,0xCC,0xC0,0xC0,0xC0,0xC0,0xC0,0x00},
    {0x7E,0x66,0x66,0x66,0x66,0xFE,0xC6,0x00},
    {0xFE,0x62,0x68,0x78,0x68,0x62,0xFE,0x00},
    {0x92,0xBA,0x7C,0x38,0x7C,0xBA,0x92,0x00},
    {0x7C,0xC6,0x06,0x3C,0x06,0xC6,0x7C,0x00},
    {0xC6,0xC6,0xCE,0xD6,0xE6,0xC6,0xC6,0x00},
    {0x82,0x7C,0xC6,0xCE,0xD6,0xE6,0xC6,0x00},
    {0xE6,0x66,0x6C,0x78,0x6C,0x66,0xE6,0x00},
    {0x3E,0x66,0x66,0x66,0xC6,0xC6,0xC6,0x00},
    {0xC6,0xEE,0xFE,0xFE,0xD6,0xC6,0xC6,0x00},
    {0xCC,0xCC,0xCC,0xFC,0xCC,0xCC,0xCC,0x00},
    {0x38,0x6C,0xC6,0xC6,0xC6,0x6C,0x38,0x00},
    {0xFE,0xC6,0xC6,0xC6,0xC6,0xC6,0xC6,0x00},
    {0xFC,0x66,0x66,0x7C,0x60,0x60,0xF0,0x00},
    {0x3C,0x66,0xC0,0xC0,0xC0,0x66,0x3C,0x00},
    {0xFC,0xB4,0x30,0x30,0x30,0x30,0x78,0x00},
    {0xCC,0xCC,0xCC,0x78,0x30,0x30,0x78,0x00},
    {0x10,0x7C,0xD6,0xD6,0x7C,0x10,0x10,0x00},
    {0xC6,0xC6,0x6C,0x38,0x38,0x6C,0xC6,0x00},
    {0xCC,0xCC,0xCC,0xCC,0xCC,0xFE,0x06,0x00},
    {0xC6,0xC6,0xC6,0x7E,0x06,0x06,0x06,0x00},
    {0xD6,0xD6,0xD6,0xD6,0xD6,0xD6,0xFE,0x00},
    {0xD6,0xD6,0xD6,0xD6,0xD6,0xFE,0x06,0x00},
    {0xE0,0x60,0x7C,0x66,0x66,0x66,0x7C,0x00},
    {0xC6,0xC6,0xF6,0xD6,0xD6,0xD6,0xF6,0x00},
    {0xC0,0xC0,0xC0,0xF8,0xCC,0xCC,0xF8,0x00},
    {0x7C,0xC6,0x06,0x3E,0x06,0xC6,0x7C,0x00},
    {0x9C,0xA2,0xA2,0xE2,0xA2,0xA2,0x9C,0x00},
    {0x7C,0xC6,0xC6,0x7E,0x36,0x66,0xC6,0x00},
};

SDL_Texture* cyrTex = nullptr;

void makeCyrTex(SDL_Renderer* r) {
    SDL_Surface* sf = SDL_CreateSurface(32 * 8, 8, SDL_PIXELFORMAT_RGBA32);
    if (!sf) return;
    for (int gi = 0; gi < 32; ++gi)
        for (int row = 0; row < 8; ++row)
            for (int col = 0; col < 8; ++col)
                SDL_WriteSurfacePixel(sf, gi * 8 + col, row, 255, 255, 255, (CYR_FONT[gi][row] & (0x80 >> col)) ? 255 : 0);
    cyrTex = SDL_CreateTextureFromSurface(r, sf);
    SDL_DestroySurface(sf);
    if (cyrTex) SDL_SetTextureScaleMode(cyrTex, SDL_SCALEMODE_NEAREST);
}

int cyrIndex(Uint32 c) {
    if (c >= 0x410 && c <= 0x42F) return (int)(c - 0x410);
    if (c >= 0x430 && c <= 0x44F) return (int)(c - 0x430);
    if (c == 0x401 || c == 0x451) return 5;
    return -1;
}

std::string prefBase() {
    static std::string base;
    static bool init = false;
    if (!init) {
        init = true;
        char* d = SDL_GetPrefPath("StarForge", "StarForge");
        if (d) { base = d; SDL_free(d); }
    }
    return base;
}

void langSave() {
    std::string path = prefBase() + "lang.txt";
    SDL_SaveFile(path.c_str(), curLang == LANG_RU ? "ru" : "en", 2);
}

void langInit() {
    int lang = -1;
    std::string path = prefBase() + "lang.txt";
    size_t sz = 0;
    char* d = (char*)SDL_LoadFile(path.c_str(), &sz);
    if (d) {
        if (sz >= 2 && d[0] == 'r' && d[1] == 'u') lang = LANG_RU;
        else if (sz >= 2 && d[0] == 'e' && d[1] == 'n') lang = LANG_EN;
        SDL_free(d);
    }
    if (lang < 0) {
        lang = LANG_EN;
        int n = 0;
        SDL_Locale** loc = SDL_GetPreferredLocales(&n);
        if (loc) {
            if (n > 0 && loc[0] && loc[0]->language && SDL_strcasecmp(loc[0]->language, "ru") == 0) lang = LANG_RU;
            SDL_free(loc);
        }
    }
    curLang = lang;
}

void langToggle() {
    curLang = (curLang == LANG_RU) ? LANG_EN : LANG_RU;
    langSave();
}

std::string pad(const std::string& s, size_t n) {
    size_t l = utf8Len(s);
    return l >= n ? s : s + std::string(n - l, ' ');
}

std::vector<std::string> wrap(const std::string& s, size_t width) {
    std::vector<std::string> out;
    std::istringstream is(s);
    std::string word, line;
    while (is >> word) {
        if (!line.empty() && utf8Len(line) + 1 + utf8Len(word) > width) {
            out.push_back(line);
            line.clear();
        }
        if (!line.empty()) line += ' ';
        line += word;
    }
    if (!line.empty()) out.push_back(line);
    return out;
}

std::string clip(const std::string& s, size_t n) {
    const char* p = s.c_str();
    size_t i = 0;
    while (*p && i < n) { utf8Next(p); ++i; }
    return *p ? s.substr(0, (size_t)(p - s.c_str())) : s;
}

void setCol(SDL_Renderer* r, Col c) { SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255); }

Col mul(Col c, double f) {
    auto k = [f](Uint8 v) { return (Uint8)std::clamp((int)(v * f), 0, 255); };
    return {k(c.r), k(c.g), k(c.b)};
}
Col mix(Col a, Col b, double t) {
    auto k = [t](Uint8 x, Uint8 y) { return (Uint8)std::clamp((int)(x + (y - x) * t), 0, 255); };
    return {k(a.r, b.r), k(a.g, b.g), k(a.b, b.b)};
}

void text(SDL_Renderer* r, float x, float y, Col c, const std::string& s) {
    setCol(r, c);
    float px = x, runX = x;
    std::string run;
    for (const char* p = s.c_str(); *p;) {
        Uint32 cp = utf8Next(p);
        int gi = cyrIndex(cp);
        if (gi < 0) {
            if (run.empty()) runX = px;
            run += (cp < 0x80) ? (char)cp : '?';
        } else {
            if (!run.empty()) { SDL_RenderDebugText(r, runX, y, run.c_str()); run.clear(); }
            if (!cyrTex) makeCyrTex(r);
            if (cyrTex) {
                SDL_FRect from = {(float)(gi * 8), 0.0f, 8.0f, 8.0f}, to = {px, y, 8.0f, 8.0f};
                SDL_SetTextureColorMod(cyrTex, c.r, c.g, c.b);
                SDL_RenderTexture(r, cyrTex, &from, &to);
            }
        }
        px += 8.0f;
    }
    if (!run.empty()) SDL_RenderDebugText(r, runX, y, run.c_str());
}

Col blackbody(double T) {
    double t = T / 100.0, rr, gg, bb;
    rr = (t <= 66) ? 255 : 329.698727446 * std::pow(t - 60, -0.1332047592);
    gg = (t <= 66) ? 99.4708025861 * std::log(t) - 161.1195681661
                   : 288.1221695283 * std::pow(t - 60, -0.0755148492);
    if (t >= 66) bb = 255;
    else if (t <= 19) bb = 0;
    else bb = 138.5177312231 * std::log(t - 10) - 305.0447927307;
    auto q = [](double v) { return (Uint8)(std::lround(std::clamp(v, 0.0, 255.0) / 51.0) * 51); };
    return {q(rr), q(gg), q(bb)};
}

struct Rng {
    uint32_t s;
    explicit Rng(uint32_t x) : s(x ? x : 1u) {}
    uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    double uni() { return (next() & 0xFFFFFF) / 16777216.0; }
};

double wrapPi(double a) {
    while (a > PI) a -= 2.0 * PI;
    while (a < -PI) a += 2.0 * PI;
    return a;
}

double wrap2Pi(double a) {
    a = std::fmod(a, 2.0 * PI);
    return a < 0 ? a + 2.0 * PI : a;
}

void disc(SDL_Renderer* r, float cx, float cy, int rad, Col c) {
    setCol(r, c);
    cx = std::floor(cx);
    cy = std::floor(cy);
    for (int dy = -rad; dy <= rad; ++dy) {
        int dx = (int)std::floor(std::sqrt((double)rad * rad - (double)dy * dy + rad * 0.5));
        SDL_FRect rc{cx - dx, cy + dy, (float)(2 * dx + 1), 1.0f};
        SDL_RenderFillRect(r, &rc);
    }
}

void dither(SDL_Renderer* r, int cx, int cy, int rad, int mode, Col c) {
    static std::vector<SDL_FPoint> pts;
    pts.clear();
    for (int y = -rad; y <= rad; ++y)
        for (int x = -rad; x <= rad; ++x) {
            if (x * x + y * y > rad * rad) continue;
            int sx = cx + x, sy = cy + y;
            bool on = (mode == 0) ? (((sx + sy) & 1) == 0) : (((sx & 1) == 0) && ((sy & 1) == 0));
            if (on) pts.push_back({(float)sx, (float)sy});
        }
    setCol(r, c);
    if (!pts.empty()) SDL_RenderPoints(r, pts.data(), (int)pts.size());
}

void ring(SDL_Renderer* r, float cx, float cy, float rad, float flat, float dotStep, Col c) {
    static std::vector<SDL_FPoint> pts;
    pts.clear();
    int n = std::max(8, (int)(2.0f * (float)PI * rad / dotStep));
    for (int i = 0; i < n; ++i) {
        float a = (float)(2.0 * PI * i / n);
        pts.push_back({std::floor(cx + std::cos(a) * rad), std::floor(cy + std::sin(a) * rad * flat)});
    }
    setCol(r, c);
    SDL_RenderPoints(r, pts.data(), (int)pts.size());
}

enum Kind { ROCKY = 0, ICEG = 1, GASG = 2 };

Kind kindOf(double radiusRE) { return radiusRE >= 8.0 ? GASG : (radiusRE >= RADIUS_GAP ? ICEG : ROCKY); }
Str kindStr(int k) { return k == GASG ? S_KIND_GASG : (k == ICEG ? S_KIND_ICEG : S_KIND_ROCKY); }
const char* kindName(int k) { return TR(kindStr(k)); }
Col kindCol(int k) { return k == GASG ? Col{225, 170, 100} : (k == ICEG ? Col{110, 195, 225} : Col{175, 140, 105}); }

Kind moonKind(double massME, double radiusRE) { return 5.514 * massME / (radiusRE * radiusRE * radiusRE) >= 2.5 ? ROCKY : ICEG; }
const char* moonKindName(int k) { return k == ICEG ? TR(S_MOON_ICY) : TR(S_MOON_ROCKY); }
Col moonCol(int k) { return k == ICEG ? Col{205, 220, 235} : Col{170, 150, 130}; }

struct Planet {
    std::string name;
    double mass = 1, radius = 1;
    double q = 1, Q = 1;
    double albedo = 0.3;
    double w = 0, M0 = 0;
    int kind = ROCKY;
    Col col{175, 140, 105};
    double a = 1, e = 0, period = 1, omegaVis = 1, teq = 255, deff = 1;
    int rad = 3;
    double oa = 1, oe = 0, ow = 0;
    double x = 0, y = 0, vx = 0, vy = 0, wacc = 0, wprev = 0;
    int atm = -1;
    double pbar = 0;
};

struct Star {
    double M = 1, L = 1, R = 1;
    double T = 0, rho = 0, logg = 0, vesc = 0, Tc = 0, life = 0, mbol = 0, peak = 0;
    double hzIn = 0, hzOut = 0, snow = 0, Lw = 0, Rkm = 0, Mkg = 0;
    bool hzExtrap = false;
    std::string cls;
    Str kindId = S_ST_MS, fateId = S_FATE_HE;
    Col col{255, 255, 255};
    std::vector<Planet> planets;
    double mapMin = 0.02, mapMax = 100;
    int nHz = 0;
    double sx = 0, sy = 0, svx = 0, svy = 0;
    bool moons = false;
    std::string pname;
    double pMassME = 1, pRadiusRE = 1, starDist = 1, starM = 1;
    double hill = 0, stable = 0, roche = 0, rocheRigid = 0;
};

double msRadius(double M) { return M < 1.0 ? std::pow(M, 0.8) : std::pow(M, 0.57); }

double teqAt(double L, double albedo, double d) {
    return T0_AU * std::pow(L, 0.25) * std::pow(1.0 - albedo, 0.25) / std::sqrt(d);
}

enum Gas { GAS_NONE = 0, GAS_N2O2, GAS_CO2, GAS_N2CH4, GAS_H2HE, N_GAS };

struct GasInfo { Str name; const char* tag; double mu; double kappa; double fRel; Col col; };
const GasInfo GASES[N_GAS] = {
    {S_G_NONE, "none", 0.0, 0.0, 0.0, {0, 0, 0}},
    {S_G_N2O2, "N2/O2", 28.97, 8.1e-5, 1.0, {90, 150, 255}},
    {S_G_CO2, "CO2", 44.01, 1.4e-4, 40.0, {235, 170, 100}},
    {S_G_N2CH4, "N2/CH4", 28.6, 7.0e-6, 40.0, {235, 150, 60}},
    {S_G_H2HE, "H2/He", 2.35, 2.0e-4, 1.0, {200, 205, 230}},
};

struct AtmPreset { Str name; int gas; double p; };
const AtmPreset ATM_PRESETS[4] = {
    {S_PS_MARS, GAS_CO2, 0.0063},
    {S_PS_EARTH, GAS_N2O2, 1.013},
    {S_PS_TITAN, GAS_N2CH4, 1.45},
    {S_PS_VENUS, GAS_CO2, 92.0},
};

double hash01(double a, double b) {
    double x = std::sin(a * 12.9898 + b * 78.233) * 43758.5453;
    return x - std::floor(x);
}

double bodyFlux(const Star& s, const Planet& p) {
    return s.moons ? s.L / (s.starDist * s.starDist) : s.L / (p.deff * p.deff);
}

bool hasSurface(const Star& s, const Planet& p) { return s.moons || p.kind == ROCKY; }

double escapeIndex(int gas, double flux, double vescKms) {
    double smax = SHORE_S0 * std::pow(vescKms / V_ESC_EARTH, 4.0) * std::pow(GASES[gas].mu / 28.97, 2.0);
    return flux / std::max(smax, 1e-300);
}

double suggestPressure(int gas, double g, double u) {
    double p = GASES[gas].fRel * std::pow(g / G_EARTH, 2.0) * std::exp((u - 0.5) * 2.0);
    return std::clamp(p, 0.001, 200.0);
}

struct AtmInfo {
    bool surface = true;
    double g = 0, vesc = 0, flux = 1;
    double tau = 0, ts = 0, H = 0;
    double matm = 0, frac = 0, q = 0;
    int verdict = -1;
};

AtmInfo atmInfo(const Star& s, const Planet& p, int gas, double pbar) {
    AtmInfo a;
    a.surface = hasSurface(s, p);
    const double m = p.mass * MEARTH, r = p.radius * REARTH;
    a.g = GCONST * m / (r * r);
    a.vesc = std::sqrt(2.0 * GCONST * m / r) / 1000.0;
    a.flux = bodyFlux(s, p);
    a.ts = p.teq;
    if (!a.surface) {
        a.verdict = 3;
        a.H = R_GAS * p.teq / (GASES[GAS_H2HE].mu * 1e-3 * a.g);
        return a;
    }
    if (gas <= GAS_NONE || gas >= N_GAS || pbar <= 0.0) return a;
    const GasInfo& gi = GASES[gas];
    a.tau = gi.kappa * pbar * 1e5 / a.g;
    a.ts = p.teq * std::pow(1.0 + 0.75 * a.tau, 0.25);
    a.H = R_GAS * a.ts / (gi.mu * 1e-3 * a.g);
    a.matm = 4.0 * PI * r * r * pbar * 1e5 / a.g;
    a.frac = a.matm / m;
    a.q = escapeIndex(gas, a.flux, a.vesc);
    a.verdict = a.q <= 1.0 ? 0 : (a.q <= 5.0 ? 1 : 2);
    return a;
}

const char* waterPhase(double ts, double pbar) {
    if (pbar < 0.006117) return ts < 273.15 ? TR(S_W_ICE_THIN) : TR(S_W_VAP_THIN);
    if (ts >= 647.0) return TR(S_W_SUPER);
    const double tb = std::min(1.0 / (1.0 / 373.15 - 2.045e-4 * std::log(pbar / 1.01325)), 647.0);
    if (ts < 273.15) return TR(S_W_FROZEN);
    return ts <= tb ? TR(S_W_LIQ) : TR(S_W_STEAM);
}

void autoAtm(const Star& s, Planet& p) {
    if (!hasSurface(s, p)) {
        p.atm = GAS_H2HE;
        p.pbar = 1.0;
        return;
    }
    const double m = p.mass * MEARTH, r = p.radius * REARTH;
    const double g = GCONST * m / (r * r);
    const double vesc = std::sqrt(2.0 * GCONST * m / r) / 1000.0;
    const double flux = bodyFlux(s, p);
    const double u = hash01(p.mass, p.radius + p.q), u2 = hash01(p.q + 1.0, p.mass * 7.0 + p.radius);
    const int gas = p.teq < 150.0 ? GAS_N2CH4 : (u < 0.6 ? GAS_CO2 : GAS_N2O2);
    const double q = escapeIndex(gas, flux, vesc);
    if (q > 5.0) {
        p.atm = GAS_NONE;
        p.pbar = 0.0;
        return;
    }
    double pr = suggestPressure(gas, g, u2);
    if (q > 1.0) pr = std::max(pr * 0.02, 10.0 * PBAR_MIN);
    p.atm = gas;
    p.pbar = std::min(pr, PBAR_MAX);
}

void fixAtmospheres(Star& s) {
    for (auto& p : s.planets) {
        if (!hasSurface(s, p)) {
            p.atm = GAS_H2HE;
            p.pbar = 1.0;
        } else if (p.atm < 0 || p.atm >= N_GAS) {
            autoAtm(s, p);
        }
    }
}

struct HZ { double in, out; bool extrap; };
HZ hzLimits(double L, double Teff) {
    bool ex = Teff < 2600.0 || Teff > 7200.0;
    double T = std::clamp(Teff, 2600.0, 7200.0) - 5780.0;
    auto seff = [T](double s0, double a, double b, double c, double d) { return s0 + T * (a + T * (b + T * (c + T * d))); };
    double si = seff(1.0140, 8.1774e-5, 1.7063e-9, -4.3241e-12, -6.6462e-16);
    double so = seff(0.3438, 5.8942e-5, 1.6558e-9, -3.0045e-12, -5.2983e-16);
    return {std::sqrt(L / si), std::sqrt(L / so), ex};
}

double msLifetimeGyr(double m) {
    auto f = [&](double a, double b) { return std::pow(10.0, a * std::log10(m) + b); };
    if (m <= 1.3) return f(-0.6545, 1.0);
    if (m <= 3.0) return f(-3.7, 1.35);
    if (m <= 7.0) return f(-2.51, 0.77);
    if (m <= 15.0) return f(-1.78, 0.17);
    if (m <= 60.0) return f(-0.86, -0.94);
    return 1.2 * std::pow(m, -1.85) + 0.003;
}

void derive(Planet& p, double Ms, double L) {
    p.a = 0.5 * (p.q + p.Q);
    p.e = (p.Q - p.q) / (p.Q + p.q);
    p.period = std::sqrt(p.a * p.a * p.a / (Ms + p.mass * MSUN_PER_ME));
    p.omegaVis = std::min(3.0, 0.6 / std::pow(std::max(p.period, 0.01), 0.45));
    p.deff = p.a * std::pow(1.0 - p.e * p.e, 0.25);
    p.teq = teqAt(L, p.albedo, p.deff);
    p.rad = std::clamp((int)std::lround(2.6 + 1.1 * std::log2(p.radius)), 2, 7);
    p.oa = p.a; p.oe = p.e; p.ow = p.w;
}

void refreshSystem(Star& s) {
    const double Rau = s.R * AU_PER_RSUN;
    double minq = 1e30, maxQ = 0;
    s.nHz = 0;
    if (s.moons) {
        const bool hz = s.starDist >= s.hzIn && s.starDist <= s.hzOut;
        for (auto& p : s.planets) {
            derive(p, s.M, s.L);
            p.omegaVis = std::min(3.0, 0.6 / std::pow(std::max(p.period * 20.0, 0.01), 0.45));
            p.teq = teqAt(s.L, p.albedo, s.starDist);
            double rl = p.radius / RE_PER_RL;
            p.rad = std::clamp((int)std::lround(2.0 + 1.2 * std::log2(1.0 + rl)), 2, 5);
            minq = std::min(minq, p.q);
            maxQ = std::max(maxQ, p.Q);
            if (hz) ++s.nHz;
        }
        if (s.planets.empty()) {
            s.mapMin = std::max(1.2 * Rau, s.roche * 0.9);
            s.mapMax = std::max(s.mapMin * 8.0, s.roche * 10.0);
        } else {
            s.mapMin = std::max(1.2 * Rau, std::min(minq * 0.6, s.roche * 0.9));
            s.mapMax = std::max(maxQ * 1.6, s.mapMin * 8.0);
        }
        fixAtmospheres(s);
        return;
    }
    for (auto& p : s.planets) {
        derive(p, s.M, s.L);
        minq = std::min(minq, p.q);
        maxQ = std::max(maxQ, p.Q);
        if (p.deff >= s.hzIn && p.deff <= s.hzOut) ++s.nHz;
    }
    if (s.planets.empty()) {
        s.mapMin = std::max(1.5 * Rau, s.hzIn * 0.5);
        s.mapMax = std::max({s.mapMin * 8.0, s.snow * 1.5});
    } else {
        s.mapMin = std::max(1.5 * Rau, std::min(minq * 0.6, s.hzIn * 0.85));
        s.mapMax = std::max({maxQ * 1.25, s.snow * 1.1, s.mapMin * 8.0});
    }
    fixAtmospheres(s);
}

struct Tpl {
    const char* name;
    double m, r, q, Q, A;
    Col col;
    double L0, w0;
    int atm = GAS_NONE;
    double pbar = 0;
};

const Tpl SOLAR[8] = {
    {"Mercury", 0.0553, 0.3829, 0.3075, 0.4667, 0.068, {160, 150, 140}, 252.25032350, 77.45779628},
    {"Venus", 0.815, 0.9499, 0.7184, 0.7282, 0.77, {230, 200, 130}, 181.97909950, 131.60246718, GAS_CO2, 92.0},
    {"Earth", 1.0, 1.0, 0.9833, 1.0167, 0.294, {60, 150, 225}, 100.46457166, 102.93768193, GAS_N2O2, 1.013},
    {"Mars", 0.1074, 0.5320, 1.3814, 1.6660, 0.25, {210, 100, 60}, -4.55343205, -23.94362959, GAS_CO2, 0.0063},
    {"Jupiter", 317.83, 10.973, 4.9501, 5.4570, 0.503, {225, 170, 100}, 34.39644051, 14.72847983, GAS_H2HE, 1.0},
    {"Saturn", 95.16, 9.140, 9.0412, 10.1238, 0.342, {230, 205, 140}, 49.95424423, 92.59887831, GAS_H2HE, 1.0},
    {"Uranus", 14.54, 3.981, 18.2861, 20.0965, 0.30, {130, 220, 230}, 313.23810451, 170.95427630, GAS_H2HE, 1.0},
    {"Neptune", 17.15, 3.865, 29.8100, 30.3299, 0.29, {70, 110, 230}, -55.12002969, 44.96476227, GAS_H2HE, 1.0},
};

const Tpl GALILEAN[4] = {
    {"Io", 0.014953, 0.28592, 420.07, 423.53, 0.52, {230, 200, 90}, 0, 0},
    {"Europa", 0.008037, 0.24498, 664.8, 677.4, 0.60, {225, 215, 195}, 0, 0},
    {"Ganymede", 0.024813, 0.41346, 1069.0, 1071.8, 0.43, {160, 145, 130}, 0, 0},
    {"Callisto", 0.018015, 0.37832, 1868.8, 1896.6, 0.11, {110, 100, 90}, 0, 0},
};

void buildPlanets(Star& s, bool real, Rng& rng) {
    const double Rau = s.R * AU_PER_RSUN;
    double sc = std::cbrt(s.M);
    if (SOLAR[0].q * sc * 0.93 < 3.0 * Rau) sc = 3.0 * Rau / (SOLAR[0].q * 0.93);
    for (int i = 0; i < 8; ++i) {
        const Tpl& t = SOLAR[i];
        Planet p;
        p.name = real ? std::string(t.name) : std::string(1, (char)('b' + i));
        double ja = real ? 1.0 : 0.93 + 0.14 * rng.uni();
        double jm = real ? 1.0 : std::exp((rng.uni() - 0.5) * 1.2);
        double jr = real ? 1.0 : 0.95 + 0.1 * rng.uni();
        double aw = rng.uni() * 2.0 * PI, m0 = rng.uni() * 2.0 * PI;
        if (real) {
            aw = wrap2Pi(t.w0 * PI / 180.0);
            m0 = wrap2Pi((t.L0 - t.w0) * PI / 180.0);
            p.q = t.q;
            p.Q = t.Q;
        } else {
            double a = 0.5 * (t.q + t.Q) * sc * ja;
            double e = (t.Q - t.q) / (t.Q + t.q);
            e = std::min(0.08, e * (0.4 + 1.6 * rng.uni()));
            p.q = a * (1.0 - e);
            p.Q = a * (1.0 + e);
        }
        p.mass = t.m * jm;
        p.radius = t.r * std::pow(jm, t.r < 2.5 ? 0.27 : (t.r < 8.0 ? 0.4 : 0.05)) * jr;
        p.albedo = real ? t.A : std::clamp(t.A + (rng.uni() - 0.5) * 0.2, 0.02, 0.9);
        p.w = aw;
        p.M0 = m0;
        p.col = t.col;
        p.kind = kindOf(p.radius);
        if (real) {
            p.atm = t.atm;
            p.pbar = t.pbar;
        }
        s.planets.push_back(p);
    }
}

struct SpT { const char* n; double T; };
const SpT SPT[] = {
    {"O3", 44900}, {"O4", 42900}, {"O5", 41400}, {"O6", 39500}, {"O7", 37100}, {"O8", 35100}, {"O9", 33300},
    {"B0", 31400}, {"B1", 26000}, {"B2", 20600}, {"B3", 17000}, {"B4", 16400}, {"B5", 15700}, {"B6", 14500},
    {"B7", 14000}, {"B8", 12300}, {"B9", 10700}, {"A0", 9700},  {"A1", 9300},  {"A2", 8800},  {"A3", 8600},
    {"A4", 8250},  {"A5", 8100},  {"A6", 7910},  {"A7", 7760},  {"A8", 7590},  {"A9", 7400},  {"F0", 7220},
    {"F1", 7020},  {"F2", 6820},  {"F3", 6750},  {"F4", 6670},  {"F5", 6550},  {"F6", 6350},  {"F7", 6280},
    {"F8", 6180},  {"F9", 6050},  {"G0", 5930},  {"G1", 5860},  {"G2", 5770},  {"G3", 5720},  {"G4", 5680},
    {"G5", 5660},  {"G6", 5600},  {"G7", 5550},  {"G8", 5480},  {"G9", 5380},  {"K0", 5270},  {"K1", 5170},
    {"K2", 5100},  {"K3", 4830},  {"K4", 4600},  {"K5", 4440},  {"K6", 4300},  {"K7", 4100},  {"K8", 3990},
    {"K9", 3930},  {"M0", 3850},  {"M1", 3660},  {"M2", 3560},  {"M3", 3430},  {"M4", 3210},  {"M5", 3060},
    {"M6", 2810},  {"M7", 2680},  {"M8", 2570},  {"M9", 2380},
};

std::string spectral(double T) {
    size_t best = 0;
    double bd = 1e30;
    for (size_t i = 0; i < sizeof SPT / sizeof SPT[0]; ++i) {
        double d = std::fabs(std::log(T / SPT[i].T));
        if (d < bd) { bd = d; best = i; }
    }
    return SPT[best].n;
}

Star build(double M, double L, double R, uint32_t reseed, bool real) {
    Star s;
    s.M = M; s.L = L; s.R = R;
    s.T = TSUN * std::pow(L / (R * R), 0.25);
    const double Mkg = M * MSUN, Rm = R * RSUN;
    s.Mkg = Mkg;
    s.Lw = L * LSUN;
    s.Rkm = Rm / 1000.0;
    s.rho = Mkg / (4.0 / 3.0 * PI * Rm * Rm * Rm) / 1000.0;
    s.logg = std::log10(GCONST * Mkg / (Rm * Rm) * 100.0);
    s.vesc = std::sqrt(2.0 * GCONST * Mkg / Rm) / 1000.0;
    s.Tc = 1.57e7 * M / R;
    s.life = msLifetimeGyr(M);
    s.mbol = 4.74 - 2.5 * std::log10(L);
    s.peak = 2.8978e6 / s.T;
    HZ hz = hzLimits(L, s.T);
    s.hzIn = hz.in;
    s.hzOut = hz.out;
    s.hzExtrap = hz.extrap;
    s.snow = std::pow(T0_AU / 170.0, 2.0) * std::sqrt(L);
    s.col = blackbody(s.T);

    const double ratio = R / msRadius(M);
    const char* lc;
    if (ratio <= 1.5) { s.kindId = S_ST_MS; lc = "V"; }
    else if (ratio <= 3.0) { s.kindId = S_ST_SUB; lc = "IV"; }
    else if (M < 8.0) { s.kindId = S_ST_GIANT; lc = "III"; }
    else if (ratio <= 8.0) { s.kindId = S_ST_BRIGHT; lc = "II"; }
    else { s.kindId = S_ST_SUPER; lc = "I"; }
    s.cls = spectral(s.T) + " " + lc;

    if (M < 0.5) s.fateId = S_FATE_HE;
    else if (M < 9.0) s.fateId = S_FATE_CO;
    else if (M < 25.0) s.fateId = S_FATE_NS;
    else s.fateId = S_FATE_BH;

    uint32_t seed = (uint32_t)(uint64_t)(M * 1000.0) * 2654435761u ^
                    (uint32_t)(uint64_t)(L * 977.0) * 40503u ^
                    (uint32_t)(uint64_t)(R * 1013.0) * 69069u ^ (reseed * 0x9E3779B9u);
    Rng rng(seed);
    for (int i = 0; i < 4; ++i) rng.next();
    buildPlanets(s, real, rng);
    refreshSystem(s);
    return s;
}

struct Prim {
    std::string name = "Jupiter";
    double mass = 317.83, radius = 10.973;
    double dist = 5.2038;
    double L = 1.0, Ms = 1.0;
};

int moonProblem(const Star& s, double mME, double rRE, double q, double Q, std::string& msg) {
    const double rho = 5.514 * mME / (rRE * rRE * rRE);
    if (mME > 0.1 * s.pMassME) {
        msg = fmt(TR(S_MP_DOUBLE), mME, s.pMassME);
        return 4;
    }
    if (rho < 0.3 || rho > 12.0) {
        msg = fmt(TR(S_MP_DENS), rho);
        return 5;
    }
    const double Rau = s.R * AU_PER_RSUN;
    if (q <= Rau * 1.05) {
        msg = fmt(TR(S_MP_INSIDE), q / AU_PER_MM,
                  Rau / AU_PER_MM, Rau * 1.05 / AU_PER_MM);
        return 6;
    }
    const double rocheRigid = 1.26 * Rau * std::cbrt(s.rho / rho);
    if (q < rocheRigid) {
        msg = fmt(TR(S_MP_ROCHE),
                  q / AU_PER_MM, rocheRigid / AU_PER_MM);
        return 6;
    }
    if (Q > s.stable) {
        msg = fmt(TR(S_MP_STABLE),
                  Q / AU_PER_MM, s.stable / AU_PER_MM);
        return 7;
    }
    return 0;
}

void generateMoons(Star& s, bool real, Rng& rng) {
    const double stableMm = s.stable / AU_PER_MM;
    double sc = 1.0, ms = 1.0;
    if (!real) {
        sc = std::min(s.pRadiusRE / 10.973, 0.9 * stableMm / GALILEAN[3].Q);
        ms = s.pMassME / 317.83;
    }
    for (int i = 0; i < 4; ++i) {
        const Tpl& t = GALILEAN[i];
        Planet p;
        double ja = real ? 1.0 : 0.93 + 0.14 * rng.uni();
        double jm = real ? 1.0 : std::exp((rng.uni() - 0.5) * 1.0);
        double jr = real ? 1.0 : 0.95 + 0.1 * rng.uni();
        double aw = rng.uni() * 2.0 * PI, m0 = rng.uni() * 2.0 * PI;
        if (real) {
            p.q = t.q * AU_PER_MM;
            p.Q = t.Q * AU_PER_MM;
        } else {
            double a = 0.5 * (t.q + t.Q) * sc * ja;
            double e = (t.Q - t.q) / (t.Q + t.q);
            e = std::min(0.08, e * (0.4 + 1.6 * rng.uni()) + 0.005 * rng.uni());
            p.q = a * (1.0 - e) * AU_PER_MM;
            p.Q = a * (1.0 + e) * AU_PER_MM;
        }
        p.mass = t.m * ms * jm;
        p.radius = t.r * std::cbrt(ms * jm) * jr;
        p.albedo = real ? t.A : std::clamp(t.A + (rng.uni() - 0.5) * 0.2, 0.02, 0.9);
        p.w = aw;
        p.M0 = m0;
        p.col = t.col;
        p.kind = moonKind(p.mass, p.radius);
        if (real) {
            p.atm = GAS_NONE;
            p.pbar = 0.0;
        }
        std::string msg;
        if (!real && moonProblem(s, p.mass, p.radius, p.q, p.Q, msg) != 0) continue;
        p.name = real ? std::string(t.name) : std::string(1, (char)('a' + (int)s.planets.size()));
        s.planets.push_back(p);
    }
    if (s.planets.empty()) {
        double lo = std::max(s.roche * 1.5, s.R * AU_PER_RSUN * 1.5), hi = s.stable * 0.8;
        if (lo < hi) {
            Planet p;
            double a = std::sqrt(lo * hi);
            p.q = a * 0.98;
            p.Q = a * 1.02;
            p.mass = ME_PER_ML;
            p.radius = RE_PER_RL;
            p.albedo = 0.3;
            p.w = rng.uni() * 2.0 * PI;
            p.M0 = rng.uni() * 2.0 * PI;
            p.kind = moonKind(p.mass, p.radius);
            p.col = moonCol(p.kind);
            p.name = "a";
            s.planets.push_back(p);
        }
    }
}

Star buildPlanetary(const Prim& pr, uint32_t reseed, bool real, const std::vector<Planet>* keep, bool force, bool* regen) {
    Star s;
    s.moons = true;
    s.pname = pr.name;
    s.pMassME = pr.mass;
    s.pRadiusRE = pr.radius;
    s.starDist = pr.dist;
    s.starM = pr.Ms;
    s.L = pr.L;
    s.M = pr.mass * MSUN_PER_ME;
    s.R = pr.radius * REARTH / RSUN;
    const double Mkg = pr.mass * MEARTH, Rm = pr.radius * REARTH;
    s.Mkg = Mkg;
    s.Rkm = Rm / 1000.0;
    s.rho = 5.514 * pr.mass / (pr.radius * pr.radius * pr.radius);
    s.logg = std::log10(GCONST * Mkg / (Rm * Rm) * 100.0);
    s.vesc = std::sqrt(2.0 * GCONST * Mkg / Rm) / 1000.0;
    HZ hz = hzLimits(pr.L, 5780.0);
    s.hzIn = hz.in;
    s.hzOut = hz.out;
    s.snow = std::pow(T0_AU / 170.0, 2.0) * std::sqrt(pr.L);
    s.hill = pr.dist * std::cbrt(s.M / (3.0 * pr.Ms));
    s.stable = HILL_STABLE * s.hill;
    s.roche = 2.44 * pr.radius * AU_PER_RE * std::cbrt(s.rho / 3.0);
    s.rocheRigid = 1.26 * pr.radius * AU_PER_RE * std::cbrt(s.rho / 3.0);
    s.kindId = kindStr(kindOf(pr.radius));
    s.col = kindCol(kindOf(pr.radius));

    bool useKeep = false;
    if (keep) {
        useKeep = true;
        if (!force)
            for (auto& p : *keep) {
                std::string m;
                if (moonProblem(s, p.mass, p.radius, p.q, p.Q, m) != 0) { useKeep = false; break; }
            }
    }
    if (useKeep) {
        s.planets = *keep;
    } else {
        if (keep && regen) *regen = true;
        uint32_t seed = (uint32_t)(uint64_t)(pr.mass * 1000.0) * 2654435761u ^ (uint32_t)(uint64_t)(pr.radius * 977.0) * 40503u ^
                        (uint32_t)(uint64_t)(pr.dist * 1013.0) * 69069u ^ (reseed * 0x9E3779B9u);
        Rng rng(seed);
        for (int i = 0; i < 4; ++i) rng.next();
        generateMoons(s, real, rng);
    }
    refreshSystem(s);
    return s;
}

double orbitPx(const Star& s, double a, double rmax) {
    double f = std::log(a / s.mapMin) / std::log(s.mapMax / s.mapMin);
    return 36.0 + std::clamp(f, 0.0, 1.0) * (rmax - 36.0);
}

double orbitR(const Planet& p, double theta) { return p.oa * (1.0 - p.oe * p.oe) / (1.0 + p.oe * std::cos(theta)); }

double trueAnomaly(const Planet& p, double t) {
    double M = std::fmod(p.M0 + t * p.omegaVis, 2.0 * PI);
    double E = p.e > 0.8 ? PI : M + p.e * std::sin(M);
    for (int i = 0; i < 20; ++i) E -= (E - p.e * std::sin(E) - M) / (1.0 - p.e * std::cos(E));
    return 2.0 * std::atan2(std::sqrt(1.0 + p.e) * std::sin(E / 2.0), std::sqrt(1.0 - p.e) * std::cos(E / 2.0));
}

void initPlanet(const Star& s, Planet& p, double th) {
    double mu = G_AU * (s.M + p.mass * MSUN_PER_ME);
    double r = p.a * (1.0 - p.e * p.e) / (1.0 + p.e * std::cos(th));
    double phi = th + p.w, c = std::cos(phi), sn = std::sin(phi);
    double h = std::sqrt(mu * p.a * (1.0 - p.e * p.e));
    double vr = mu / h * p.e * std::sin(th), vt = mu / h * (1.0 + p.e * std::cos(th));
    p.x = s.sx + r * c;
    p.y = s.sy + r * sn;
    p.vx = s.svx + vr * c - vt * sn;
    p.vy = s.svy + vr * sn + vt * c;
    p.oa = p.a; p.oe = p.e; p.ow = p.w;
    p.wacc = 0; p.wprev = p.w;
}

void recenter(Star& s) {
    double mt = s.M, rx = 0, ry = 0, rvx = 0, rvy = 0;
    for (auto& p : s.planets) {
        double m = p.mass * MSUN_PER_ME;
        mt += m;
        rx += m * (p.x - s.sx); ry += m * (p.y - s.sy);
        rvx += m * (p.vx - s.svx); rvy += m * (p.vy - s.svy);
    }
    double nsx = -rx / mt, nsy = -ry / mt, nvx = -rvx / mt, nvy = -rvy / mt;
    for (auto& p : s.planets) {
        double dx = p.x - s.sx, dy = p.y - s.sy, dvx = p.vx - s.svx, dvy = p.vy - s.svy;
        p.x = nsx + dx; p.y = nsy + dy; p.vx = nvx + dvx; p.vy = nvy + dvy;
    }
    s.sx = nsx; s.sy = nsy; s.svx = nvx; s.svy = nvy;
}

void initNBody(Star& s, double t) {
    s.sx = s.sy = s.svx = s.svy = 0;
    for (auto& p : s.planets) initPlanet(s, p, trueAnomaly(p, t));
    recenter(s);
}

void starOffsetAU(const Star& s, double t, bool dyn, double& ox, double& oy) {
    double mt = s.M, cx = 0, cy = 0;
    if (dyn) {
        cx = s.M * s.sx; cy = s.M * s.sy;
        for (auto& p : s.planets) {
            double m = p.mass * MSUN_PER_ME;
            mt += m; cx += m * p.x; cy += m * p.y;
        }
        ox = s.sx - cx / mt;
        oy = s.sy - cy / mt;
        return;
    }
    for (auto& p : s.planets) {
        double m = p.mass * MSUN_PER_ME, th = trueAnomaly(p, t), r = orbitR(p, th), ang = th + p.w;
        mt += m; cx += m * r * std::cos(ang); cy += m * r * std::sin(ang);
    }
    ox = -cx / mt;
    oy = -cy / mt;
}

void advance(Star& s, double h, int steps, double boost) {
    const size_t n = s.planets.size() + 1;
    static std::vector<double> X, Y, VX, VY, Mm, AX, AY;
    X.resize(n); Y.resize(n); VX.resize(n); VY.resize(n); Mm.resize(n); AX.resize(n); AY.resize(n);
    X[0] = s.sx; Y[0] = s.sy; VX[0] = s.svx; VY[0] = s.svy; Mm[0] = s.M;
    for (size_t i = 1; i < n; ++i) {
        const Planet& p = s.planets[i - 1];
        X[i] = p.x; Y[i] = p.y; VX[i] = p.vx; VY[i] = p.vy; Mm[i] = p.mass * MSUN_PER_ME;
    }
    const double k = boost / (C_AU * C_AU), GM = G_AU * s.M;
    auto acc = [&]() {
        std::fill(AX.begin(), AX.end(), 0.0);
        std::fill(AY.begin(), AY.end(), 0.0);
        for (size_t i = 0; i < n; ++i)
            for (size_t j = i + 1; j < n; ++j) {
                double dx = X[j] - X[i], dy = Y[j] - Y[i];
                double r2 = dx * dx + dy * dy + 1e-24;
                double inv = G_AU / (r2 * std::sqrt(r2));
                AX[i] += Mm[j] * inv * dx; AY[i] += Mm[j] * inv * dy;
                AX[j] -= Mm[i] * inv * dx; AY[j] -= Mm[i] * inv * dy;
            }
        if (boost > 0)
            for (size_t i = 1; i < n; ++i) {
                double rx = X[i] - X[0], ry = Y[i] - Y[0], vx = VX[i] - VX[0], vy = VY[i] - VY[0];
                double r2 = rx * rx + ry * ry + 1e-24, r = std::sqrt(r2);
                double nx = rx / r, ny = ry / r, v2 = vx * vx + vy * vy, nv = nx * vx + ny * vy;
                double coef = GM * k / r2, fa = 4.0 * GM / r - v2;
                double px = coef * (fa * nx + 4.0 * nv * vx), py = coef * (fa * ny + 4.0 * nv * vy);
                double mag = std::hypot(px, py), lim = 0.5 * GM / r2;
                if (mag > lim) { px *= lim / mag; py *= lim / mag; }
                AX[i] += px; AY[i] += py;
                AX[0] -= Mm[i] / Mm[0] * px; AY[0] -= Mm[i] / Mm[0] * py;
            }
    };
    acc();
    for (int st = 0; st < steps; ++st) {
        for (size_t i = 0; i < n; ++i) {
            VX[i] += 0.5 * h * AX[i]; VY[i] += 0.5 * h * AY[i];
            X[i] += h * VX[i]; Y[i] += h * VY[i];
        }
        acc();
        for (size_t i = 0; i < n; ++i) { VX[i] += 0.5 * h * AX[i]; VY[i] += 0.5 * h * AY[i]; }
    }
    s.sx = X[0]; s.sy = Y[0]; s.svx = VX[0]; s.svy = VY[0];
    for (size_t i = 1; i < n; ++i) {
        Planet& p = s.planets[i - 1];
        p.x = X[i]; p.y = Y[i]; p.vx = VX[i]; p.vy = VY[i];
    }
}

void updateDisplay(Star& s, bool dyn) {
    for (auto& p : s.planets) {
        if (!dyn) { p.oa = p.a; p.oe = p.e; p.ow = p.w; continue; }
        double rx = p.x - s.sx, ry = p.y - s.sy, vx = p.vx - s.svx, vy = p.vy - s.svy;
        double r = std::hypot(rx, ry), v2 = vx * vx + vy * vy;
        double mu = G_AU * (s.M + p.mass * MSUN_PER_ME);
        double eps = 0.5 * v2 - mu / r;
        if (eps >= 0) continue;
        double a = -mu / (2.0 * eps), rv = rx * vx + ry * vy;
        double ex = ((v2 - mu / r) * rx - rv * vx) / mu, ey = ((v2 - mu / r) * ry - rv * vy) / mu;
        double e = std::hypot(ex, ey);
        if (a <= 0 || a > 1e6) continue;
        p.oa = a;
        p.oe = std::min(e, 0.98);
        if (e > 1e-4) {
            double w = std::atan2(ey, ex);
            p.wacc += wrapPi(w - p.wprev);
            p.wprev = w;
            p.ow = w;
        }
    }
}

struct ViewGeo {
    float cx, cy;
    float scx, scy;
    double rmax;
    float flat;
    bool dyn;
};

void planetScreen(const Star& s, const Planet& p, double t, const ViewGeo& g, float& px, float& py, double& ang) {
    double r;
    if (g.dyn) {
        double rx = p.x - s.sx, ry = p.y - s.sy;
        r = std::hypot(rx, ry);
        ang = std::atan2(ry, rx);
    } else {
        double th = trueAnomaly(p, t);
        r = orbitR(p, th);
        ang = th + p.w;
    }
    double rp = orbitPx(s, r, g.rmax);
    px = std::floor(g.scx + (float)(std::cos(ang) * rp));
    py = std::floor(g.scy - (float)(std::sin(ang) * rp * g.flat));
}

void orbitRing(SDL_Renderer* r, const Star& s, const Planet& p, const ViewGeo& g, float step, Col c) {
    static std::vector<SDL_FPoint> pts;
    pts.clear();
    int n = std::clamp((int)(2.0 * PI * orbitPx(s, p.oa * (1.0 + p.oe), g.rmax) / step), 48, 700);
    for (int i = 0; i < n; ++i) {
        double th = 2.0 * PI * i / n;
        double rp = orbitPx(s, orbitR(p, th), g.rmax);
        double ang = th + p.ow;
        pts.push_back({std::floor(g.scx + (float)(std::cos(ang) * rp)), std::floor(g.scy - (float)(std::sin(ang) * rp * g.flat))});
    }
    setCol(r, c);
    SDL_RenderPoints(r, pts.data(), (int)pts.size());
}

int pickPlanet(const Star& s, double t, const ViewGeo& g, float mx, float my) {
    int best = -1;
    double bd = 1e9;
    for (size_t i = 0; i < s.planets.size(); ++i) {
        float px, py;
        double ang;
        planetScreen(s, s.planets[i], t, g, px, py, ang);
        double d = std::hypot(mx - px, my - py);
        if (d <= s.planets[i].rad + 8 && d < bd) { bd = d; best = (int)i; }
    }
    if (best >= 0) return best;
    double dx = mx - g.scx, dy = (g.scy - my) / g.flat;
    double phi = std::atan2(dy, dx), rr = std::hypot(dx, dy);
    double scale = std::hypot(std::cos(phi), g.flat * std::sin(phi));
    for (size_t i = 0; i < s.planets.size(); ++i) {
        const Planet& p = s.planets[i];
        double d = std::fabs(rr - orbitPx(s, orbitR(p, phi - p.ow), g.rmax)) * scale;
        if (d <= 6.0 && d < bd) { bd = d; best = (int)i; }
    }
    return best;
}

struct Err {
    bool on = false;
    int field = -1, pos = 0, len = 1;
    std::string msg, shown;
};

const Str FIELD_NAME[10] = {S_FN_MASS, S_FN_LUM, S_FN_RAD, S_FN_PNAME, S_FN_PMASS, S_FN_PRAD, S_FN_MIN, S_FN_MAX, S_FN_ALB, S_FN_SYS};
const Str TOP_PL[3] = {S_TP_MASS, S_TP_RAD, S_TP_DIST};
const Str PRIM_EXTRA[3] = {S_PX_NAME, S_PX_L, S_PX_M};
const Str MOON_FIELD[6] = {S_MF_NAME, S_MF_MASS, S_MF_RAD, S_MF_MIN, S_MF_MAX, S_MF_ALB};

void fail(Err& e, int f, int pos, int len, const std::string& msg, const std::string& shown) {
    e.on = true; e.field = f; e.pos = pos; e.len = std::max(1, len); e.msg = msg; e.shown = shown;
}

bool parseField(const std::string& s, int f, double& out, int& lead, int& clen, Err& e, bool allowZero = false) {
    size_t lo = s.find_first_not_of(" \t");
    if (lo == std::string::npos) {
        fail(e, f, 0, 1, TR(S_PF_EMPTY), s);
        return false;
    }
    size_t hi = s.find_last_not_of(" \t");
    std::string core = s.substr(lo, hi - lo + 1);
    lead = (int)lo;
    clen = (int)core.size();

    for (size_t i = 0; i < core.size(); ++i) {
        char c = core[i];
        if (std::isdigit((unsigned char)c) || (c != '\0' && std::string("+-.eE").find(c) != std::string::npos))
            continue;
        std::string m;
        if (c == ',') m = TR(S_PF_COMMA);
        else if (c == ' ' || c == '\t') m = TR(S_PF_SPACE);
        else if (std::isalpha((unsigned char)c)) m = fmt(TR(S_PF_LETTER), c);
        else m = fmt(TR(S_PF_CHAR), c);
        fail(e, f, (int)(lo + i), 1, m, s);
        return false;
    }

    errno = 0;
    char* end = nullptr;
    double v = std::strtod(core.c_str(), &end);
    size_t used = (size_t)(end - core.c_str());
    if (used == 0) {
        fail(e, f, (int)lo, clen, TR(S_PF_INVALID), s);
        return false;
    }
    if (used < core.size()) {
        fail(e, f, (int)(lo + used), 1,
             fmt(TR(S_PF_MALFORMED), core[used]), s);
        return false;
    }
    if (!std::isfinite(v) || (errno == ERANGE && std::fabs(v) > 1.0)) {
        fail(e, f, (int)lo, clen, TR(S_PF_RANGE), s);
        return false;
    }
    if (v < 0.0) {
        fail(e, f, (int)lo, clen, allowZero ? TR(S_PF_NEG0) : TR(S_PF_NEG), s);
        return false;
    }
    if (v == 0.0 && !allowZero) {
        fail(e, f, (int)lo, clen, TR(S_PF_ZERO), s);
        return false;
    }
    out = v;
    return true;
}

bool validate(const std::string in[3], double& M, double& L, double& R, Err& e) {
    int lead[3] = {0, 0, 0}, len[3] = {1, 1, 1};
    double v[3] = {0, 0, 0};
    for (int i = 0; i < 3; ++i) {
        if (!parseField(in[i], i, v[i], lead[i], len[i], e)) return false;
        std::string m;
        if (i == 0) {
            if (v[i] < M_MIN) m = fmt(TR(S_V_M_LOW), v[i], M_MIN);
            else if (v[i] > M_MAX) m = fmt(TR(S_V_M_HIGH), v[i], M_MAX);
        } else if (i == 1) {
            if (v[i] < L_MIN) m = fmt(TR(S_V_L_LOW), v[i], L_MIN);
            else if (v[i] > L_MAX) m = fmt(TR(S_V_L_HIGH), v[i], L_MAX);
        } else {
            if (v[i] < R_MIN) m = fmt(TR(S_V_R_LOW), v[i], R_MIN);
            else if (v[i] > R_MAX) m = fmt(TR(S_V_R_HIGH), v[i], R_MAX);
        }
        if (!m.empty()) {
            fail(e, i, lead[i], len[i], m, in[i]);
            return false;
        }
    }
    M = v[0]; L = v[1]; R = v[2];

    double rmin = 0.5 * msRadius(M);
    if (R < rmin) {
        fail(e, 2, lead[2], len[2],
             fmt(TR(S_V_R_SMALL), R, M, rmin),
             in[2]);
        return false;
    }
    double ledd = 3.2e4 * M;
    if (L > ledd) {
        fail(e, 1, lead[1], len[1],
             fmt(TR(S_V_EDD), L, ledd, M),
             in[1]);
        return false;
    }
    double T = TSUN * std::pow(L / (R * R), 0.25);
    if (T > T_MAX) {
        fail(e, 2, lead[2], len[2],
             fmt(TR(S_V_T_HIGH), T, T_MAX, L),
             in[2]);
        return false;
    }
    if (T < T_MIN) {
        fail(e, 2, lead[2], len[2],
             fmt(TR(S_V_T_LOW), T, T_MIN, L),
             in[2]);
        return false;
    }
    return true;
}

bool checkName(const std::string& s, int field, size_t maxLen, Err& e, std::string& out, size_t& lead) {
    size_t lo = s.find_first_not_of(' ');
    if (lo == std::string::npos) {
        fail(e, field, 0, 1, fmt(TR(S_NM_EMPTY), (int)maxLen), s);
        return false;
    }
    size_t hi = s.find_last_not_of(' ');
    std::string core = s.substr(lo, hi - lo + 1);
    for (size_t i = 0; i < core.size(); ++i) {
        char c = core[i];
        bool ok = std::isalnum((unsigned char)c) || c == ' ' || c == '-' || c == '_' || c == '.' || c == '\'';
        if (!ok) {
            fail(e, field, (int)(lo + i), 1, fmt(TR(S_NM_CHAR), c), s);
            return false;
        }
    }
    if (!std::isalnum((unsigned char)core[0])) {
        fail(e, field, (int)lo, 1, TR(S_NM_FIRST), s);
        return false;
    }
    out = core;
    lead = lo;
    return true;
}

bool validatePlanet(const std::string pin[6], const Star& st, int self, std::string& name, double out[5], Err& e) {
    {
        size_t lead = 0;
        if (!checkName(pin[0], 3, 14, e, name, lead)) return false;
        for (size_t i = 0; i < st.planets.size(); ++i)
            if ((int)i != self && st.planets[i].name == name) {
                fail(e, 3, (int)lead, (int)name.size(), TR(S_NM_DUP_P), pin[0]);
                return false;
            }
    }
    int lead[5] = {0, 0, 0, 0, 0}, len[5] = {1, 1, 1, 1, 1};
    double v[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < 5; ++i) {
        if (!parseField(pin[1 + i], 4 + i, v[i], lead[i], len[i], e, i == 4)) return false;
        std::string m;
        switch (i) {
            case 0:
                if (v[i] < 1e-4 || v[i] > 4000.0)
                    m = fmt(TR(S_P_MASS), v[i]);
                break;
            case 1:
                if (v[i] < 0.05 || v[i] > 25.0) m = fmt(TR(S_P_RAD), v[i]);
                break;
            case 2:
            case 3:
                if (v[i] < 1e-3 || v[i] > 1e5) m = fmt(TR(S_P_DIST), v[i]);
                break;
            default:
                if (v[i] > 0.99) m = fmt(TR(S_ALB), v[i]);
                break;
        }
        if (!m.empty()) {
            fail(e, 4 + i, lead[i], len[i], m, pin[1 + i]);
            return false;
        }
    }
    const double Rau = st.R * AU_PER_RSUN;
    if (v[2] < 2.0 * Rau) {
        fail(e, 6, lead[2], len[2],
             fmt(TR(S_P_MIN_STAR), v[2], Rau, 2.0 * Rau),
             pin[3]);
        return false;
    }
    if (v[3] < v[2]) {
        fail(e, 7, lead[3], len[3],
             fmt(TR(S_P_MAX_LT), v[3], v[2]), pin[4]);
        return false;
    }
    if (v[3] > 39.0 * v[2]) {
        fail(e, 7, lead[3], len[3],
             fmt(TR(S_P_ECC), 39.0 * v[2]), pin[4]);
        return false;
    }
    double rho = 5.514 * v[0] / (v[1] * v[1] * v[1]);
    if (rho < 0.1 || rho > 30.0) {
        fail(e, 5, lead[1], len[1],
             fmt(TR(S_DENS_PL), rho),
             pin[2]);
        return false;
    }
    for (int i = 0; i < 5; ++i) out[i] = v[i];
    return true;
}

bool validatePrimary(const std::string in[3], const std::string pin[3], Err& e, Prim& out) {
    int lead[6] = {0, 0, 0, 0, 0, 0}, len[6] = {1, 1, 1, 1, 1, 1};
    double v[3] = {0, 0, 0}, sL = 1, sM = 1;
    for (int i = 0; i < 3; ++i) {
        if (!parseField(in[i], i, v[i], lead[i], len[i], e)) return false;
        std::string m;
        if (i == 0 && (v[i] < 0.05 || v[i] > 4000.0))
            m = fmt(TR(S_PR_MASS), v[i]);
        else if (i == 1 && (v[i] < 0.1 || v[i] > 25.0)) m = fmt(TR(S_PR_RAD), v[i]);
        else if (i == 2 && (v[i] < 0.01 || v[i] > 1e5)) m = fmt(TR(S_PR_DIST), v[i]);
        if (!m.empty()) {
            fail(e, i, lead[i], len[i], m, in[i]);
            return false;
        }
    }
    std::string name;
    size_t nl = 0;
    if (!checkName(pin[0], 3, 14, e, name, nl)) return false;
    if (!parseField(pin[1], 4, sL, lead[4], len[4], e)) return false;
    if (sL < L_MIN || sL > L_MAX) {
        fail(e, 4, lead[4], len[4], fmt(TR(S_PR_SL), sL, L_MIN, L_MAX), pin[1]);
        return false;
    }
    if (!parseField(pin[2], 5, sM, lead[5], len[5], e)) return false;
    if (sM < M_MIN || sM > M_MAX) {
        fail(e, 5, lead[5], len[5], fmt(TR(S_PR_SM), sM, M_MIN, M_MAX), pin[2]);
        return false;
    }
    const double rho = 5.514 * v[0] / (v[1] * v[1] * v[1]);
    if (rho < 0.1 || rho > 30.0) {
        fail(e, 1, lead[1], len[1],
             fmt(TR(S_DENS_PL), rho),
             in[1]);
        return false;
    }
    const double hill = v[2] * std::cbrt(v[0] * MSUN_PER_ME / (3.0 * sM));
    const double roche = 2.44 * v[1] * AU_PER_RE * std::cbrt(rho / 3.0);
    if (HILL_STABLE * hill < 1.5 * roche) {
        fail(e, 2, lead[2], len[2],
             fmt(TR(S_PR_CLOSE),
                 HILL_STABLE * hill / AU_PER_MM, roche / AU_PER_MM),
             in[2]);
        return false;
    }
    out.name = name;
    out.mass = v[0]; out.radius = v[1]; out.dist = v[2];
    out.L = sL; out.Ms = sM;
    return true;
}

bool validateMoon(const std::string pin[6], const Star& st, int self, std::string& name, double out[5], Err& e) {
    {
        size_t lead = 0;
        if (!checkName(pin[0], 3, 14, e, name, lead)) return false;
        for (size_t i = 0; i < st.planets.size(); ++i)
            if ((int)i != self && st.planets[i].name == name) {
                fail(e, 3, (int)lead, (int)name.size(), TR(S_NM_DUP_M), pin[0]);
                return false;
            }
    }
    int lead[5] = {0, 0, 0, 0, 0}, len[5] = {1, 1, 1, 1, 1};
    double v[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < 5; ++i) {
        if (!parseField(pin[1 + i], 4 + i, v[i], lead[i], len[i], e, i == 4)) return false;
        std::string m;
        switch (i) {
            case 0:
                if (v[i] < 1e-5 || v[i] > 100.0) m = fmt(TR(S_MO_MASS), v[i]);
                break;
            case 1:
                if (v[i] < 0.01 || v[i] > 5.0) m = fmt(TR(S_MO_RAD), v[i]);
                break;
            case 2:
            case 3:
                if (v[i] < 1.0 || v[i] > 1e7) m = fmt(TR(S_MO_DIST), v[i]);
                break;
            default:
                if (v[i] > 0.99) m = fmt(TR(S_ALB), v[i]);
                break;
        }
        if (!m.empty()) {
            fail(e, 4 + i, lead[i], len[i], m, pin[1 + i]);
            return false;
        }
    }
    if (v[3] < v[2]) {
        fail(e, 7, lead[3], len[3],
             fmt(TR(S_MO_MAX_LT), v[3], v[2]), pin[4]);
        return false;
    }
    if (v[3] > 39.0 * v[2]) {
        fail(e, 7, lead[3], len[3],
             fmt(TR(S_MO_ECC), 39.0 * v[2]), pin[4]);
        return false;
    }
    const double mME = v[0] * ME_PER_ML, rRE = v[1] * RE_PER_RL, q = v[2] * AU_PER_MM, Q = v[3] * AU_PER_MM;
    std::string msg;
    int f = moonProblem(st, mME, rRE, q, Q, msg);
    if (f != 0) {
        fail(e, f, lead[f - 4], len[f - 4], msg, pin[f - 3]);
        return false;
    }
    out[0] = mME; out[1] = rRE; out[2] = q; out[3] = Q; out[4] = v[4];
    return true;
}

std::string lifeStr(double gyr) {
    if (gyr < 1.0) return fmt(TR(S_FM_MYR), gyr * 1000.0);
    if (gyr >= 1000.0) return fmt(TR(S_FM_GYR0), gyr);
    return fmt(TR(S_FM_GYR2), gyr);
}

std::string angStr(double deg) {
    return std::fabs(deg) < 0.1 ? fmt(TR(S_FM_ARCSEC), deg * 3600.0) : fmt(TR(S_FM_DEG), deg);
}

struct Bg { float fx, fy; int br, ph; };

struct Saved {
    std::string name;
    double M = 1, L = 1, R = 1;
    std::string pname;
    double dist = 1, sL = 1, sM = 1;
    std::vector<Planet> planets;
    std::string summary;
};

std::string summaryOf(const Saved& s, bool pl) {
    if (pl) return fmt(TR(S_SUM_PL), kindName(kindOf(s.R)), s.M, s.R, (int)s.planets.size());
    double T = TSUN * std::pow(s.L / (s.R * s.R), 0.25);
    return fmt(TR(S_SUM_ST), spectral(T).c_str(), s.M, s.L, s.R, (int)s.planets.size());
}

Saved makeSaved(const std::string& name, const Star& st) {
    Saved s;
    s.name = name;
    s.planets = st.planets;
    if (st.moons) {
        s.pname = st.pname;
        s.M = st.pMassME; s.R = st.pRadiusRE;
        s.dist = st.starDist; s.sL = st.L; s.sM = st.starM;
    } else {
        s.M = st.M; s.L = st.L; s.R = st.R;
    }
    s.summary = summaryOf(s, st.moons);
    return s;
}

std::string savePath(bool pl) { return prefBase() + (pl ? "planetary.txt" : "systems.txt"); }

bool saveAll(const std::vector<Saved>& v, bool pl) {
    FILE* f = std::fopen(savePath(pl).c_str(), "w");
    if (!f) return false;
    std::fprintf(f, pl ? "STARFORGE-PLANETARY 1\n" : "STARFORGE-SYSTEMS 1\n");
    for (auto& s : v) {
        std::fprintf(f, "S %s\n", s.name.c_str());
        if (pl) std::fprintf(f, "H %.9g %.9g %.9g %.9g %.9g %s\n", s.M, s.R, s.dist, s.sL, s.sM, s.pname.c_str());
        else std::fprintf(f, "M %.9g %.9g %.9g\n", s.M, s.L, s.R);
        for (auto& p : s.planets) {
            std::fprintf(f, "P %.9g %.9g %.9g %.9g %.9g %.9g %.9g %d %d %d %d %s\n", p.mass, p.radius, p.q, p.Q, p.albedo,
                         p.w, p.M0, p.kind, (int)p.col.r, (int)p.col.g, (int)p.col.b, p.name.c_str());
            if (p.atm >= 0 && p.atm < N_GAS) std::fprintf(f, "A %d %.9g\n", p.atm, p.pbar);
        }
        std::fprintf(f, "E\n");
    }
    return std::fclose(f) == 0;
}

std::vector<Saved> loadAll(bool pl) {
    std::vector<Saved> out;
    FILE* f = std::fopen(savePath(pl).c_str(), "r");
    if (!f) return out;
    char line[512];
    Saved cur;
    bool open = false, hasHead = false, lastOk = false;
    while (std::fgets(line, sizeof line, f)) {
        size_t n = std::strlen(line);
        while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = 0;
        if (n >= 2 && line[0] == 'S' && line[1] == ' ') {
            cur = Saved();
            cur.name = clip(line + 2, MAX_SYS_NAME);
            open = true;
            hasHead = false;
            lastOk = false;
        } else if (open && !pl && n >= 2 && line[0] == 'M' && line[1] == ' ') {
            hasHead = std::sscanf(line + 2, "%lf %lf %lf", &cur.M, &cur.L, &cur.R) == 3 && std::isfinite(cur.M) &&
                      std::isfinite(cur.L) && std::isfinite(cur.R) && cur.M >= M_MIN && cur.M <= M_MAX &&
                      cur.L >= L_MIN && cur.L <= L_MAX && cur.R >= R_MIN && cur.R <= R_MAX;
        } else if (open && pl && n >= 2 && line[0] == 'H' && line[1] == ' ') {
            int used = 0;
            int got = std::sscanf(line + 2, "%lf %lf %lf %lf %lf %n", &cur.M, &cur.R, &cur.dist, &cur.sL, &cur.sM, &used);
            hasHead = got == 5 && used > 0 && cur.M >= 0.05 && cur.M <= 4000 && cur.R >= 0.1 && cur.R <= 25 && cur.dist >= 0.01 &&
                      cur.dist <= 1e5 && cur.sL >= L_MIN && cur.sL <= L_MAX && cur.sM >= M_MIN && cur.sM <= M_MAX;
            if (hasHead) {
                cur.pname = clip(line + 2 + used, 14);
                if (cur.pname.empty()) cur.pname = "?";
            }
        } else if (open && n >= 2 && line[0] == 'P' && line[1] == ' ') {
            Planet p;
            int kind = 0, r = 0, g = 0, b = 0, used = 0;
            int got = std::sscanf(line + 2, "%lf %lf %lf %lf %lf %lf %lf %d %d %d %d %n", &p.mass, &p.radius, &p.q, &p.Q,
                                  &p.albedo, &p.w, &p.M0, &kind, &r, &g, &b, &used);
            double mLo = pl ? 1e-5 * ME_PER_ML : 1e-4, mHi = pl ? 100.0 * ME_PER_ML : 4000.0;
            double rLo = pl ? 0.01 * RE_PER_RL : 0.05, rHi = pl ? 5.0 * RE_PER_RL : 25.0;
            double qLo = pl ? 0.9 * AU_PER_MM : 1e-3, QHi = pl ? 1e7 * AU_PER_MM : 1e5;
            bool ok = got == 11 && used > 0 && p.mass >= mLo && p.mass <= mHi && p.radius >= rLo && p.radius <= rHi &&
                      p.q >= qLo && p.Q >= p.q && p.Q <= QHi && p.albedo >= 0 && p.albedo <= 0.99 && std::isfinite(p.w) &&
                      std::isfinite(p.M0) && cur.planets.size() < MAX_PLANETS;
            lastOk = ok;
            if (ok) {
                p.name = clip(line + 2 + used, 14);
                if (p.name.empty()) p.name = "?";
                p.kind = std::clamp(kind, 0, 2);
                p.col = {(Uint8)std::clamp(r, 0, 255), (Uint8)std::clamp(g, 0, 255), (Uint8)std::clamp(b, 0, 255)};
                cur.planets.push_back(p);
            }
        } else if (open && n >= 2 && line[0] == 'A' && line[1] == ' ') {
            int g = 0;
            double pb = 0;
            if (lastOk && !cur.planets.empty() && std::sscanf(line + 2, "%d %lf", &g, &pb) == 2 && g >= 0 && g < N_GAS &&
                std::isfinite(pb) && pb >= 0 && pb <= PBAR_MAX && (g == GAS_NONE || pb >= PBAR_MIN)) {
                cur.planets.back().atm = g;
                cur.planets.back().pbar = g == GAS_NONE ? 0.0 : pb;
            }
            lastOk = false;
        } else if (open && n >= 1 && line[0] == 'E') {
            if (hasHead && !cur.name.empty()) {
                cur.summary = summaryOf(cur, pl);
                out.push_back(cur);
            }
            open = false;
        }
    }
    std::fclose(f);
    return out;
}

bool validateSystemName(const std::string& s, const std::vector<Saved>& saved, int curId, Err& e, std::string& out) {
    size_t lead = 0;
    if (!checkName(s, 9, MAX_SYS_NAME, e, out, lead)) return false;
    for (size_t i = 0; i < saved.size(); ++i)
        if ((int)i != curId && saved[i].name == out) {
            fail(e, 9, (int)lead, (int)out.size(),
                 TR(S_NM_DUP_S), s);
            return false;
        }
    return true;
}

struct GEntry { const char* term[LANG_COUNT]; const char* desc[LANG_COUNT]; };

const GEntry GUIDE_STARS[] = {
    {{"Overview", "Обзор"}, {"This screen builds a star and its planets. Type the star's mass, luminosity and radius in the three fields at the top, then tap BUILD (or press ENTER): the map, the planets and every value in the panel are recomputed. SUN restores the real Solar System. The panel lists what follows from your numbers; the map shows the star in the centre and each planet on its orbit. Tap a planet or its orbit to edit it. Values to try: Sun M=1 L=1 R=1; Proxima Centauri M=0.12 L=0.0017 R=0.154; Sirius A M=2.06 L=25.4 R=1.71; an illustrative red supergiant M=15 L=1e5 R=800.", "Этот экран создаёт звезду и её планеты. Введите массу, светимость и радиус звезды в трёх верхних полях и нажмите ЗАДАТЬ (или ENTER): карта, планеты и все значения в панели пересчитаются. СОЛНЦЕ возвращает реальную Солнечную систему. В панели перечислено то, что следует из ваших чисел; на карте звезда стоит в центре, а каждая планета движется по своей орбите. Коснитесь планеты или её орбиты, чтобы изменить её. Что попробовать: Солнце M=1 L=1 R=1; Проксима Центавра M=0.12 L=0.0017 R=0.154; Сириус A M=2.06 L=25.4 R=1.71; условный красный сверхгигант M=15 L=1e5 R=800."}},
    {{"Inputs", "Ввод"}, {"Mass M in solar masses (Msun), luminosity L in solar luminosities (Lsun), radius R in solar radii (Rsun). Write numbers with a decimal point, without commas or spaces; scientific notation such as 2.5e3 works. Allowed ranges: M 0.08-300, L 0.00001-10000000, R 0.08-1500. The three values must also agree with each other: R cannot be smaller than half the radius of an ordinary star of that mass (R_ms = M^0.8 below 1 Msun, M^0.57 above), L cannot exceed the Eddington limit 32000*M Lsun, and the resulting Teff must stay between 2000 and 60000 K. A wrong entry is not applied: the strip at the bottom marks the exact character and explains the problem.", "Масса M в массах Солнца (Msun), светимость L в светимостях Солнца (Lsun), радиус R в радиусах Солнца (Rsun). Числа пишутся через точку, без запятых и пробелов; допустима научная запись, например 2.5e3. Допустимые диапазоны: M 0.08-300, L 0.00001-10000000, R 0.08-1500. Три значения должны согласоваться между собой: R не может быть меньше половины радиуса обычной звезды такой массы (R_гп = M^0.8 ниже 1 Msun, M^0.57 выше), L не может превышать предел Эддингтона 32000*M Lsun, а получившаяся Teff должна лежать между 2000 и 60000 K. Неверный ввод не применяется: полоса внизу отмечает точный символ и объясняет проблему."}},
    {{"Class", "Класс"}, {"Spectral class in the Morgan-Keenan system: a letter O B A F G K M from hottest to coolest, a digit 0-9 for the subclass (0 is the hotter end of a letter), and a Roman numeral for the luminosity class: V dwarf, IV subgiant, III giant, II bright giant, I supergiant. The letter and digit come from Teff on the main-sequence scale of Pecaut and Mamajek (2013), so for giants and supergiants they are only approximate. The numeral comes from how much larger R is than a main-sequence star of the same mass; classes II and I need M of 8 Msun or more. Real examples: the Sun is G2 V, Sirius A is A1 V.", "Спектральный класс по системе Моргана-Кинана: буква O B A F G K M от самых горячих к самым холодным, цифра 0-9 для подкласса (0 - более горячий конец буквы) и римская цифра класса светимости: V карлик, IV субгигант, III гигант, II яркий гигант, I сверхгигант. Буква и цифра определяются по Teff на шкале главной последовательности Pecaut и Mamajek (2013), поэтому для гигантов и сверхгигантов они лишь приблизительны. Римская цифра зависит от того, во сколько раз R больше радиуса звезды главной последовательности такой же массы; классы II и I требуют M от 8 Msun. Реальные примеры: Солнце - G2 V, Сириус A - A1 V."}},
    {{"Type", "Тип"}, {"Evolutionary stage, found by comparing R with the radius a main-sequence star of the same mass would have. Up to 1.5 times: Main sequence. Up to 3 times: Subgiant. Larger: Giant if M is below 8 Msun; for heavier stars Bright giant (up to 8 times) or Supergiant (more). Giants and supergiants are stars that have used up the hydrogen in their cores and swollen. The same ratio sets the luminosity class shown in Class.", "Стадия эволюции: радиус R сравнивается с радиусом звезды главной последовательности такой же массы. До 1.5 раз: главная последовательность. До 3 раз: субгигант. Больше: гигант, если M меньше 8 Msun; у более тяжёлых звёзд яркий гигант (до 8 раз) или сверхгигант (больше). Гиганты и сверхгиганты - звёзды, израсходовавшие водород в ядре и раздувшиеся. То же отношение определяет класс светимости в строке Класс."}},
    {{"Teff", "Teff"}, {"Effective temperature: the temperature of a black body that radiates as much light per unit of surface as the star. Teff = 5772 K * (L / R^2)^(1/4) with L and R in solar units, so at equal size a brighter star is hotter, and at equal brightness a bigger star is cooler. It sets the colour: below about 3500 K a star looks red, near 5800 K yellow-white, above about 10000 K blue-white. It also drives the spectral class, the peak wavelength and the habitable zone.", "Эффективная температура: температура абсолютно чёрного тела, излучающего с единицы поверхности столько же света, сколько звезда. Teff = 5772 K * (L / R^2)^(1/4), L и R в солнечных единицах: при равных размерах более яркая звезда горячее, а при равной яркости более крупная холоднее. Она задаёт цвет: ниже примерно 3500 K звезда красная, около 5800 K жёлто-белая, выше примерно 10000 K бело-голубая. От Teff зависят также спектральный класс, длина волны максимума и обитаемая зона."}},
    {{"Lum", "Светим."}, {"Luminosity: the total power the star radiates, in watts (the Sun: 3.828e26 W, the IAU 2015 nominal value). You enter it as L in solar luminosities. Everything related to heating scales from it: planet temperatures, the habitable zone and the snow line.", "Светимость: полная мощность излучения звезды в ваттах (Солнце: 3.828e26 Вт, номинальное значение IAU 2015). Вводится как L в светимостях Солнца. От неё зависит всё, что связано с нагревом: температуры планет, обитаемая зона и линия снега."}},
    {{"Radius", "Радиус"}, {"Radius of the star in kilometres (the Sun: 695 700 km, the IAU 2015 nominal value). You enter R in solar radii. Together with the mass it fixes the density, the surface gravity and the escape velocity.", "Радиус звезды в километрах (Солнце: 695 700 км, номинальное значение IAU 2015). Вводится R в радиусах Солнца. Вместе с массой он определяет плотность, ускорение свободного падения на поверхности и вторую космическую скорость."}},
    {{"Mass", "Масса"}, {"Mass of the star in kilograms (the Sun: 1.988e30 kg). You enter M in solar masses. Mass decides the orbital periods of the planets (Kepler's third law), the lifetime and the final fate of the star, and it is the pull that the planets feel in the N-body modes.", "Масса звезды в килограммах (Солнце: 1.988e30 кг). Вводится M в массах Солнца. Масса определяет орбитальные периоды планет (третий закон Кеплера), время жизни и конечную судьбу звезды, а в режимах N тел именно её притяжение чувствуют планеты."}},
    {{"Density", "Плотн."}, {"Mean density M / (4/3 pi R^3) in g/cm3. The Sun: 1.41, about one and a half times water. Compact red dwarfs are denser (tens of g/cm3 for the lowest masses), while giants and supergiants are thousands of times thinner than water because the same mass fills a huge volume.", "Средняя плотность M / (4/3 pi R^3) в г/см3. Солнце: 1.41, около полутора плотностей воды. Компактные красные карлики плотнее (десятки г/см3 для самых малых масс), а гиганты и сверхгиганты в тысячи раз разреженнее воды, потому что та же масса занимает огромный объём."}},
    {{"log g", "log g"}, {"Base-10 logarithm of the surface gravity in cgs units (cm/s^2). The Sun: 4.44 (about 27 400 cm/s^2, 28 times Earth's gravity). Dwarfs have a high log g and giants a low one; astronomers use it to tell a giant from a dwarf of the same temperature.", "Десятичный логарифм ускорения свободного падения на поверхности в системе СГС (см/с2). Солнце: 4.44 (около 27 400 см/с2, в 28 раз больше земного). У карликов log g велик, у гигантов мал; по нему астрономы отличают гиганта от карлика той же температуры."}},
    {{"Vesc", "Vesc"}, {"Escape velocity from the surface, sqrt(2GM/R), in km/s (the Sun: 618 km/s). It shows how tightly the star holds its own gas; the most compact stars have the highest values.", "Вторая космическая скорость у поверхности, sqrt(2GM/R), в км/с (Солнце: 618 км/с). Она показывает, насколько прочно звезда удерживает собственный газ; у самых компактных звёзд она наибольшая."}},
    {{"Tcore~", "Tядра~"}, {"A rough guess of the temperature in the core of a main-sequence star, 1.57e7 K * M/R (a virial estimate: the central temperature rises with mass and falls with radius). Hydrogen fusion needs about 10 million K, which is why very light objects do not shine as stars. It is not shown for evolved stars (subgiants and beyond): their cores are much hotter and denser than this estimate gives.", "Грубая оценка температуры в центре звезды главной последовательности, 1.57e7 K * M/R (вириальная оценка: температура в центре растёт с массой и падает с радиусом). Для горения водорода нужно около 10 миллионов K, поэтому очень лёгкие объекты не светят как звёзды. Для проэволюционировавших звёзд (субгиганты и далее) значение не показывается: их ядра намного горячее и плотнее, чем даёт эта оценка."}},
    {{"MS life", "Жизнь"}, {"Main-sequence lifetime: how long the star fuses hydrogen in its core, estimated from the initial mass alone (a fit to stellar-model results in the style of Maeder and Meynet 1989): about 10 billion years for the Sun and about 3 million years for 60 Msun. Heavier stars burn out much faster. Below 0.8 Msun it exceeds the age of the Universe (13.8 billion years) and is shown as a lower bound. It does not depend on the L and R you typed, so for a giant it is the total time the star spent on the main sequence, not what remains.", "Время жизни на главной последовательности: как долго звезда сжигает водород в ядре, по одной только начальной массе (аппроксимация результатов моделей звёзд в духе Maeder и Meynet 1989): около 10 млрд лет для Солнца и около 3 млн лет для 60 Msun. Более тяжёлые звёзды выгорают гораздо быстрее. Ниже 0.8 Msun оно превышает возраст Вселенной (13.8 млрд лет) и показывается как нижняя граница. Оно не зависит от введённых L и R, поэтому для гиганта это полное время, проведённое на главной последовательности, а не остаток."}},
    {{"Mbol", "Mbol"}, {"Bolometric absolute magnitude, 4.74 - 2.5 log10(L): the total brightness of the star, over all wavelengths, as it would appear from a distance of 10 parsecs (about 32.6 light-years). Magnitudes run backwards: a smaller or more negative number means a brighter star. The Sun: 4.74.", "Болометрическая абсолютная звёздная величина, 4.74 - 2.5 log10(L): полная яркость звезды по всем длинам волн, какой она была бы с расстояния 10 парсек (около 32.6 светового года). Шкала обратная: меньшее или более отрицательное число означает более яркую звезду. Солнце: 4.74."}},
    {{"Peak", "Пик"}, {"Wavelength at which the thermal spectrum of the star is strongest, from Wien's law: 2.898e6 nm*K / Teff, in nanometres. It is labelled UV (below 380 nm, a hot blue star), visible (380-750 nm) or IR (above 750 nm, a cool red star). The Sun peaks at about 500 nm, in the green-yellow.", "Длина волны, на которой тепловой спектр звезды самый сильный, по закону Вина: 2.898e6 нм*K / Teff, в нанометрах. Подписывается: УФ (ниже 380 нм, горячая голубая звезда), видимый (380-750 нм) или ИК (выше 750 нм, холодная красная звезда). У Солнца максимум около 500 нм, в зелёно-жёлтой области."}},
    {{"HZ", "ОЗ"}, {"Habitable zone: the range of distances where an Earth-like planet with enough water could keep liquid water on its surface (Kopparapu and others 2013). The inner edge is the moist-greenhouse limit, the outer edge the maximum-greenhouse limit; both depend on L and on Teff (the colour of the star). The fit is valid for Teff 2600-7200 K; a '*' marks a value extrapolated outside it, and for giants the zone is only a guide. The Sun: 0.99-1.71 AU. Drawn as green dashed rings on the map. It shows where life-friendly temperatures are possible, not a promise of life: the real boundary also depends on the atmosphere.", "Обитаемая зона: диапазон расстояний, где землеподобная планета с достаточным количеством воды могла бы сохранять жидкую воду на поверхности (Kopparapu и др. 2013). Внутренний край - предел влажной теплицы, внешний - предел максимального парникового эффекта; оба зависят от L и от Teff (цвета звезды). Аппроксимация верна для Teff 2600-7200 K; '*' отмечает значение, экстраполированное за этот диапазон, а для гигантов зона лишь ориентировочная. Солнце: 0.99-1.71 а.е. На карте рисуется зелёными пунктирными кольцами. Она показывает, где возможны благоприятные для жизни температуры, а не гарантирует жизнь: реальная граница зависит и от атмосферы."}},
    {{"Snow", "Л.снега"}, {"Snow (ice) line: the distance where a black body is as cold as 170 K, 2.68*sqrt(L) AU (2.7 AU for the Sun). Beyond it water ice is stable, solid material is more abundant and giant planets tend to form, which is why Jupiter sits just outside the Sun's line. A rough estimate: the real line depends on the disc. Drawn as a blue dashed ring.", "Линия снега (льда): расстояние, на котором температура абсолютно чёрного тела падает до 170 K, 2.68*sqrt(L) а.е. (2.7 а.е. для Солнца). За ней устойчив водяной лёд, твёрдого вещества больше и обычно образуются планеты-гиганты; поэтому Юпитер находится сразу за линией снега Солнца. Грубая оценка: реальная линия зависит от диска. Рисуется синим пунктирным кольцом."}},
    {{"Fate", "Судьба"}, {"How a single star ends, from its initial mass (Heger and others 2003, solar metallicity, approximate). Below 0.5 Msun: a helium white dwarf. 0.5-9 Msun: a carbon-oxygen white dwarf. 9-25 Msun: a neutron star after a Type II supernova. Above about 25 Msun: a black hole (supernova or gamma-ray burst). Companions and a different metal content can change this.", "Чем кончает жизнь одиночная звезда, по начальной массе (Heger и др. 2003, солнечная металличность, приблизительно). Ниже 0.5 Msun: гелиевый белый карлик. 0.5-9 Msun: углеродно-кислородный белый карлик. 9-25 Msun: нейтронная звезда после сверхновой типа II. Выше примерно 25 Msun: чёрная дыра (сверхновая или гамма-всплеск). Спутники и другое содержание металлов могут это изменить."}},
    {{"Planets", "Планеты"}, {"Number of planets in the system, and how many of them have an orbit-averaged stellar flux that places them inside the habitable zone.", "Число планет в системе и сколько из них имеют усреднённый по орбите поток излучения звезды, помещающий их в обитаемую зону."}},
    {{"Wobble", "Колебание"}, {"The star does not stand still: it and its planets circle their common centre of mass (the grey cross on the map). The star's distance from it is given in solar radii (the Sun-Jupiter centre of mass lies about 1 Rsun from the Sun's centre). On screen the shift is exaggerated: 6 pixels per solar radius, never more than a tenth of the view. Heavier or more numerous planets enlarge it, and changing a planet's mass changes it at once. In the N-body modes the star really responds to the planets' gravity.", "Звезда не стоит на месте: она и её планеты обращаются вокруг общего центра масс (серый крест на карте). Расстояние звезды до него показано в радиусах Солнца (центр масс Солнца и Юпитера лежит примерно в 1 Rsun от центра Солнца). На экране смещение преувеличено: 6 пикселей на солнечный радиус, но не более десятой части вида. Более тяжёлые или многочисленные планеты увеличивают его, а изменение массы планеты меняет его сразу. В режимах N тел звезда действительно реагирует на гравитацию планет."}},
    {{"Map", "Карта"}, {"The star sits at one focus of each dashed orbit. The map looks down on the system from its north pole, so bodies circle counter-clockwise. Distances use a logarithmic scale so that inner orbits are not squashed; the scale always includes the habitable zone and the snow line. Green dashed rings: the habitable zone. Blue dashed ring: the snow line. A planet with an atmosphere of 0.01 bar or more gets a coloured halo. Generated planets are placed for the star's mass (their distances scale with the cube root of the mass), so when you change L the rings shift against the orbits. Top left of the sky: the class, Teff, the motion model and, in the N-body modes, the clock and the wobble.", "Звезда находится в фокусе каждой пунктирной орбиты. Карта показана с северного полюса системы, поэтому тела движутся против часовой стрелки. Расстояния даны в логарифмическом масштабе, чтобы внутренние орбиты не сжимались; масштаб всегда включает обитаемую зону и линию снега. Зелёные пунктирные кольца: обитаемая зона. Синее пунктирное кольцо: линия снега. Планета с атмосферой от 0.01 бар получает цветной ореол. Сгенерированные планеты размещаются под массу звезды (их расстояния масштабируются с кубическим корнем массы), поэтому при смене L кольца смещаются относительно орбит. Вверху слева на небе: класс, Teff, модель движения и, в режимах N тел, часы и колебание."}},
};

const GEntry GUIDE_PLANETS[] = {
    {{"Overview", "Обзор"}, {"Tap a planet or its orbit on the map to select it; its fields appear below the star fields. Change any field and tap BUILD (or press ENTER). Name, mass, radius, closest distance (Min), farthest distance (Max) and albedo describe a planet completely; everything else in the panel is computed from them and from the star. ADD puts a new planet in the largest gap between orbits, DEL removes the selected one and ATM sets its atmosphere. Tap empty sky to go back to the star.", "Коснитесь планеты или её орбиты на карте, чтобы выбрать её; её поля появятся под полями звезды. Измените любое поле и нажмите ЗАДАТЬ (или ENTER). Имя, масса, радиус, ближайшее расстояние (Мин), дальнейшее расстояние (Макс) и альбедо полностью описывают планету; всё остальное в панели вычисляется из них и из звезды. ДОБАВ помещает новую планету в самый большой промежуток между орбитами, УДАЛ удаляет выбранную, АТМ задаёт её атмосферу. Коснитесь пустого неба, чтобы вернуться к звезде."}},
    {{"Name", "Имя"}, {"Up to 14 characters. Latin letters, digits, space and - _ . ' are allowed, the first character must be a letter or a digit, and no other planet may have the same name. The map shows only the first letter next to the planet.", "До 14 символов. Допустимы латинские буквы, цифры, пробел и - _ . ', первый символ должен быть буквой или цифрой, и у другой планеты не может быть такого же имени. На карте рядом с планетой рисуется только первая буква."}},
    {{"Mass[ME]", "Масса[ME]"}, {"Mass in Earth masses (1 ME = 5.972e24 kg). Examples: Mars 0.107, Earth 1, Neptune 17.1, Jupiter 318. Mass sets the gravity and the escape velocity, slightly changes the orbital period, decides how strongly the planet disturbs the others in the N-body modes and how large the star's wobble is.", "Масса в массах Земли (1 ME = 5.972e24 кг). Примеры: Марс 0.107, Земля 1, Нептун 17.1, Юпитер 318. Масса определяет гравитацию и вторую космическую скорость, слегка меняет орбитальный период, задаёт, насколько сильно планета возмущает другие в режимах N тел, и размер колебания звезды."}},
    {{"Rad [RE]", "Рад. [RE]"}, {"Radius in Earth radii (1 RE = 6371 km, volumetric mean). It sets the class: below 1.75 RE Rocky; 1.75-8 RE Neptune-like (mini-Neptunes and ice giants); 8 RE and above Gas giant. Close-in real planets show a gap in the radius distribution around 1.5-2.0 RE, which is why rocky stops at 1.75. Examples: Mars 0.53, Earth 1, Neptune 3.88, Jupiter 11.2. The class decides whether the atmosphere can be edited.", "Радиус в радиусах Земли (1 RE = 6371 км, объёмное среднее). Он задаёт класс: ниже 1.75 RE каменная; 1.75-8 RE тип Нептуна (мини-Нептуны и ледяные гиганты); от 8 RE газовый гигант. У реальных близких к звезде планет есть провал в распределении радиусов около 1.5-2.0 RE, поэтому каменная кончается на 1.75. Примеры: Марс 0.53, Земля 1, Нептун 3.88, Юпитер 11.2. От класса зависит, можно ли менять атмосферу."}},
    {{"Min [AU]", "Мин [а.е.]"}, {"Closest distance to the star (perihelion) in astronomical units. 1 AU = 149.6 million km, the mean Earth-Sun distance. It must lie outside the star and must not make the orbit too elongated (see Limits).", "Наименьшее расстояние до звезды (перигелий) в астрономических единицах. 1 а.е. = 149.6 млн км, среднее расстояние от Земли до Солнца. Оно должно лежать за пределами звезды и не делать орбиту слишком вытянутой (см. Пределы)."}},
    {{"Max [AU]", "Макс[а.е.]"}, {"Farthest distance (aphelion) in astronomical units. It cannot be smaller than Min. Equal values give a circular orbit; the more they differ, the more elongated the ellipse and the stronger the seasons.", "Наибольшее расстояние (афелий) в астрономических единицах. Оно не может быть меньше Мин. Равные значения дают круговую орбиту; чем больше они различаются, тем более вытянут эллипс и сильнее сезоны."}},
    {{"Albedo", "Альбедо"}, {"Bond albedo, from 0 to 0.99: the fraction of the incoming starlight that the planet reflects. A higher albedo means a colder planet. Earth 0.29, Venus 0.77 (bright thick clouds), Mercury 0.07 (NASA fact sheets), Jupiter 0.50 (Cassini, Li and others 2018). When a planet has an atmosphere, enter the value with the clouds included.", "Альбедо Бонда от 0 до 0.99: доля падающего света звезды, которую отражает планета. Чем выше альбедо, тем холоднее планета. Земля 0.29, Венера 0.77 (яркие плотные облака), Меркурий 0.07 (справочники NASA), Юпитер 0.50 (Cassini, Li и др. 2018). Если у планеты есть атмосфера, вводите значение с учётом облаков."}},
    {{"Type", "Тип"}, {"Class by radius (Rocky / Neptune-like / Gas giant). ', in HZ' is added when the orbit-averaged flux puts the planet inside the habitable zone.", "Класс по радиусу (каменная / тип Нептуна / газовый гигант). ', в ОЗ' добавляется, когда усреднённый по орбите поток помещает планету в обитаемую зону."}},
    {{"Density", "Плотн."}, {"Mean density 5.514 g/cm3 * M/R^3 (Earth units). Typical values: rocky 3-6, Neptune-like 1.3-1.7, gas giants 0.7-1.6; Earth 5.51, Saturn 0.69. The allowed range is 0.1-30: a combination of mass and radius outside it is rejected as unphysical.", "Средняя плотность 5.514 г/см3 * M/R^3 (в земных единицах). Типичные значения: каменные 3-6, тип Нептуна 1.3-1.7, газовые гиганты 0.7-1.6; Земля 5.51, Сатурн 0.69. Допустимый диапазон 0.1-30: сочетание массы и радиуса вне него отвергается как физически неверное."}},
    {{"Gravity", "Гравит."}, {"Surface gravity GM/R^2 in m/s2, followed by the same in units of g (1 g = 9.81 m/s2). Earth 9.82 m/s2, Mars 3.7, Jupiter about 25 at the cloud tops. It controls how thick an atmosphere a given amount of gas makes (see Pressure).", "Ускорение свободного падения на поверхности GM/R^2 в м/с2, затем то же в единицах g (1 g = 9.81 м/с2). Земля 9.82 м/с2, Марс 3.7, Юпитер около 25 на верхней кромке облаков. Оно определяет, какую плотную атмосферу создаёт данное количество газа (см. Давление)."}},
    {{"Vesc", "Vesc"}, {"Escape velocity from the surface in km/s (Earth 11.2, Jupiter about 60). The higher it is, the better the planet keeps its atmosphere (see Escape).", "Вторая космическая скорость у поверхности в км/с (Земля 11.2, Юпитер около 60). Чем она выше, тем лучше планета удерживает атмосферу (см. Утечка)."}},
    {{"Year", "Год"}, {"Orbital period from Kepler's third law, P = sqrt(a^3 / (Mstar + m)) years, where the planet's own mass is included. Periods shorter than a year are shown in days.", "Орбитальный период по третьему закону Кеплера, P = sqrt(a^3 / (Mзв + m)) лет, где учтена масса самой планеты. Периоды короче года показываются в сутках."}},
    {{"Orbit", "Орбита"}, {"e = (Q-q)/(Q+q) is the eccentricity (0 is a circle, close to 1 a very elongated ellipse; the maximum here is 0.95). a = (q+Q)/2 is the semi-major axis in AU. In the N-body modes the current (osculating) values are shown, which drift as the planets disturb each other.", "e = (Q-q)/(Q+q) - эксцентриситет (0 - окружность, близкий к 1 - сильно вытянутый эллипс; максимум здесь 0.95). a = (q+Q)/2 - большая полуось в а.е. В режимах N тел показываются текущие (оскулирующие) значения, которые дрейфуют из-за взаимных возмущений планет."}},
    {{"Teq", "Teq"}, {"Equilibrium temperature for the orbit-averaged flux of the star: 278.3 K * L^(1/4) * (1-A)^(1/4) / sqrt(d), with d = a*(1-e^2)^(1/4) in AU. It is the temperature of a planet without a greenhouse effect. Give the planet an atmosphere on the ATM page to get the surface temperature Ts (Earth's real mean is 288 K and Venus's 737 K, against Teq of 255 K and 227 K).", "Равновесная температура для усреднённого по орбите потока звезды: 278.3 K * L^(1/4) * (1-A)^(1/4) / sqrt(d), где d = a*(1-e^2)^(1/4) в а.е. Это температура планеты без парникового эффекта. Задайте планете атмосферу на странице АТМ, чтобы получить температуру поверхности Ts (реальная средняя у Земли 288 K, у Венеры 737 K, при Teq 255 K и 227 K)."}},
    {{"Teq q/Q", "Teq q/Q"}, {"Equilibrium temperature at the closest and at the farthest point of the orbit. A big difference means strong seasons. In the N-body modes this row is replaced by Dperi.", "Равновесная температура в ближайшей и в самой дальней точке орбиты. Большая разница означает сильные сезоны. В режимах N тел эта строка заменяется на Dperi."}},
    {{"Dperi", "Dпери"}, {"Accumulated shift of the perihelion direction since the N-body run started, measured on the osculating orbit (the Kepler ellipse that matches the current position and velocity). With 1PN it grows by 6 pi GM / (c^2 a (1-e^2)) per orbit: for Mercury about 43 arcseconds per century. Without 1PN it shows only the slower pull of the other planets.", "Накопленный сдвиг направления перигелия с начала расчёта N тел, измеренный по оскулирующей орбите (эллипсу Кеплера, соответствующему текущим положению и скорости). С 1PN он растёт на 6 pi GM / (c^2 a (1-e^2)) за оборот: для Меркурия около 43 угловых секунд за столетие. Без 1PN он показывает лишь более медленное влияние других планет."}},
    {{"Mode", "Режим"}, {"MODE switches the motion model. Kepler: each planet follows its own unchanging ellipse; time is compressed so that outer planets still visibly move. Newton: real N-body gravity between the star and all planets (AU, years, solar masses, leapfrog integrator); orbits slowly change, planets disturb each other and the star circles the common centre of mass. Newton + 1PN adds the first post-Newtonian correction of general relativity to the star's field, which makes the perihelion advance. The x1e4 and x1e6 variants multiply that correction so it becomes visible in a short run. A planet that falls into the star or is thrown beyond 100000 AU is removed.", "РЕЖИМ переключает модель движения. Кеплер: каждая планета идёт по своему неизменному эллипсу; время сжато, чтобы даже внешние планеты заметно двигались. Ньютон: настоящая гравитация N тел между звездой и всеми планетами (а.е., годы, массы Солнца, интегратор leapfrog); орбиты медленно меняются, планеты возмущают друг друга, а звезда движется вокруг общего центра масс. Ньютон + 1PN добавляет первую постньютоновскую поправку общей теории относительности к полю звезды, из-за чего перигелий смещается. Варианты x1e4 и x1e6 умножают эту поправку, чтобы она стала видна за короткий расчёт. Планета, упавшая на звезду или выброшенная дальше 100000 а.е., удаляется."}},
    {{"Start", "Старт"}, {"The real Solar System starts with the planets at their true heliocentric longitudes for the J2000 epoch (approximate JPL positions; orbital inclinations are ignored). Generated systems start with random phases.", "Реальная Солнечная система начинается с планет на их истинных гелиоцентрических долготах на эпоху J2000 (приблизительные положения JPL; наклонения орбит игнорируются). Сгенерированные системы начинаются со случайных фаз."}},
    {{"Buttons", "Кнопки"}, {"ADD puts a new planet in the largest gap between orbits, DEL removes the selected one, SPEED steps through x1-x64 for the whole system, PAUSE freezes it, NEW generates a fresh system and SUN restores the real Solar System. SAVE stores the system in My Star Systems (a new name makes a copy, the same name overwrites). ATM (F10) opens the atmosphere editor of the selected planet. MENU returns to the start screen. GUIDE opens this reference; EN/RU switches the language.", "ДОБАВ помещает новую планету в самый большой промежуток между орбитами, УДАЛ удаляет выбранную, СКОР переключает x1-x64 для всей системы, ПАУЗА замораживает её, НОВАЯ генерирует систему заново, а СОЛНЦЕ восстанавливает реальную Солнечную систему. СОХР сохраняет систему в Мои звёздные системы (новое имя создаёт копию, то же имя перезаписывает). АТМ (F10) открывает редактор атмосферы выбранной планеты. МЕНЮ возвращает на начальный экран. СПРАВ открывает этот справочник; EN/RU переключает язык."}},
    {{"Editing", "Правка"}, {"Tap a planet or its orbit to select it, change the fields, then tap BUILD or press ENTER. A wrong entry is explained and the exact character is marked. In the N-body modes an edited planet continues from its current direction on the new orbit, and the star's motion is rebalanced for the new mass. Changing the radius so that the class changes also resets the atmosphere to a plausible default.", "Коснитесь планеты или её орбиты, чтобы выбрать её, измените поля и нажмите ЗАДАТЬ или ENTER. Неверный ввод объясняется, а точный символ отмечается. В режимах N тел изменённая планета продолжает движение из текущего направления по новой орбите, а движение звезды перебалансируется под новую массу. Если изменение радиуса меняет класс, атмосфера также сбрасывается на правдоподобное значение по умолчанию."}},
    {{"Limits", "Пределы"}, {"Planet: mass 0.0001-4000 ME (above that it would be a brown dwarf), radius 0.05-25 RE, distance 0.001-100000 AU, albedo 0-0.99, density 0.1-30 g/cm3 (checked from mass and radius together). Min must lie outside the star; Max must be at least Min; the orbit may not be too elongated (eccentricity at most 0.95, that is Max at most 39 times Min). The system holds up to 12 planets. In the N-body modes a planet that falls into the star or goes beyond 100000 AU is removed with a message.", "Планета: масса 0.0001-4000 ME (выше был бы коричневый карлик), радиус 0.05-25 RE, расстояние 0.001-100000 а.е., альбедо 0-0.99, плотность 0.1-30 г/см3 (проверяется по массе и радиусу вместе). Мин должно лежать за пределами звезды; Макс не меньше Мин; орбита не может быть слишком вытянутой (эксцентриситет не больше 0.95, то есть Макс не больше 39 Мин). В системе до 12 планет. В режимах N тел планета, упавшая на звезду или ушедшая дальше 100000 а.е., удаляется с сообщением."}},
};

const GEntry GUIDE_PRIMARY[] = {
    {{"Overview", "Обзор"}, {"This screen shows a planet and its moons instead of a star and its planets. The default system is Jupiter with its four Galilean moons. Edit the planet with the top fields (mass, radius and distance to the star) and the lower ones (name, star luminosity and star mass), then tap BUILD. Tap a moon or its orbit to edit that moon, and tap empty sky to return to the planet. ADD creates a new moon and DEL removes the selected one.", "Этот экран показывает планету и её луны вместо звезды и её планет. Система по умолчанию - Юпитер с четырьмя галилеевыми лунами. Меняйте планету верхними полями (масса, радиус и расстояние до звезды) и нижними (имя, светимость и масса звезды), затем нажмите ЗАДАТЬ. Коснитесь луны или её орбиты, чтобы изменить эту луну, и коснитесь пустого неба, чтобы вернуться к планете. ДОБАВ создаёт новую луну, а УДАЛ удаляет выбранную."}},
    {{"Mass[ME]", "Масса[ME]"}, {"Mass of the central planet in Earth masses (1 ME = 5.972e24 kg). Jupiter 318, Saturn 95, Neptune 17.1. A more massive planet has a larger Hill sphere and holds more distant moons.", "Масса центральной планеты в массах Земли (1 ME = 5.972e24 кг). Юпитер 318, Сатурн 95, Нептун 17.1. Чем массивнее планета, тем больше её сфера Хилла и тем более далёкие луны она удерживает."}},
    {{"Radius", "Радиус"}, {"Radius of the central planet in Earth radii (1 RE = 6371 km). Below 1.75 RE Rocky; 1.75-8 RE Neptune-like; 8 RE and above Gas giant. Jupiter 11.2, Saturn 9.4. The radius also sets the Roche limit.", "Радиус центральной планеты в радиусах Земли (1 RE = 6371 км). Ниже 1.75 RE каменная; 1.75-8 RE тип Нептуна; от 8 RE газовый гигант. Юпитер 11.2, Сатурн 9.4. Радиус также определяет предел Роша."}},
    {{"Dist[AU]", "Расст[а.е]"}, {"Distance of the central planet from its star in astronomical units. It sets the size of the Hill sphere and the temperature of the moons.", "Расстояние центральной планеты от звезды в астрономических единицах. Оно определяет размер сферы Хилла и температуру лун."}},
    {{"Name", "Имя"}, {"Up to 14 characters, shown at the top left of the sky.", "До 14 символов, показывается вверху слева на небе."}},
    {{"L [Lsun]", "L [Lsun]"}, {"Luminosity of the star in solar units. It heats the moons (see Teq of a moon). For the 'in HZ' label the star is assumed to have a Sun-like spectrum.", "Светимость звезды в солнечных единицах. Она нагревает луны (см. Teq луны). Для метки 'в ОЗ' считается, что у звезды солнечный спектр."}},
    {{"M [Msun]", "M [Msun]"}, {"Mass of the star in solar masses. It decides how large the Hill sphere is: a heavier star pulls harder on the moons.", "Масса звезды в массах Солнца. Она определяет размер сферы Хилла: чем тяжелее звезда, тем сильнее она тянет луны."}},
    {{"Type", "Тип"}, {"Class of the central planet by radius: Rocky, Neptune-like or Gas giant.", "Класс центральной планеты по радиусу: каменная, тип Нептуна или газовый гигант."}},
    {{"Density", "Плотн."}, {"Mean density 5.514 g/cm3 * M/R^3 (Earth units). Jupiter 1.33, Saturn 0.69, Earth 5.51. The allowed range is 0.1-30.", "Средняя плотность 5.514 г/см3 * M/R^3 (в земных единицах). Юпитер 1.33, Сатурн 0.69, Земля 5.51. Допустимый диапазон 0.1-30."}},
    {{"Gravity", "Гравит."}, {"Gravity at the surface (for a giant, at the top of the clouds) GM/R^2 in m/s2 and in g.", "Ускорение свободного падения на поверхности (у гиганта - на верхней кромке облаков) GM/R^2 в м/с2 и в g."}},
    {{"Vesc", "Vesc"}, {"Escape velocity in km/s (Jupiter 59.5, Earth 11.2).", "Вторая космическая скорость в км/с (Юпитер 59.5, Земля 11.2)."}},
    {{"Hill R", "R Хилла"}, {"Hill radius d*(m/3M)^(1/3) in Mm (1 Mm = 1000 km): the region around the planet where its gravity wins over the star's. Moons must stay well inside it.", "Радиус Хилла d*(m/3M)^(1/3) в Мм (1 Мм = 1000 км): область вокруг планеты, где её гравитация сильнее гравитации звезды. Луны должны оставаться глубоко внутри неё."}},
    {{"Stable", "Устойч."}, {"0.49 of the Hill radius (Domingos and others 2006, circular orbits): prograde moons on wider orbits are eventually pulled away by the star; the true limit is smaller if the planet's orbit is eccentric. Shown as the blue dashed ring on the map.", "0.49 радиуса Хилла (Domingos и др. 2006, круговые орбиты): прямые луны на более далёких орбитах со временем отрываются звездой; настоящий предел меньше, если орбита планеты эксцентрична. Показан синим пунктирным кольцом на карте."}},
    {{"Roche", "Роша"}, {"Fluid Roche limit 2.44 R (rho_planet / rho_moon)^(1/3) for a moon of density 3 g/cm3: a strengthless moon closer than this is torn apart by tides. Shown as the red dashed ring.", "Жидкий предел Роша 2.44 R (rho_планеты / rho_луны)^(1/3) для луны плотностью 3 г/см3: лишённая прочности луна ближе этого предела разрывается приливными силами. Показан красным пунктирным кольцом."}},
    {{"Roche r", "Роша тв"}, {"Rigid-body Roche limit 1.26 R (rho_planet / rho_moon)^(1/3): the absolute minimum for a solid moon. Moons are rejected only inside this limit, because small cohesive bodies can survive between the two limits.", "Предел Роша для твёрдого тела 1.26 R (rho_планеты / rho_луны)^(1/3): абсолютный минимум для твёрдой луны. Луны отвергаются только внутри этого предела, потому что малые связные тела могут выжить между двумя пределами."}},
    {{"Moons", "Луны"}, {"Number of moons in the system (up to 12).", "Число лун в системе (до 12)."}},
    {{"Wobble", "Колебание"}, {"The planet is not fixed either: it and its moons circle their common centre of mass (the grey cross). The planet's distance from it is given in km and is drawn greatly exaggerated (6 pixels per 1% of the planet's radius, never more than a tenth of the view). Heavier moons enlarge it, and changing a moon's mass changes it at once.", "Планета тоже не неподвижна: она и её луны обращаются вокруг общего центра масс (серый крест). Расстояние планеты до него дано в км и нарисовано с большим преувеличением (6 пикселей на 1% радиуса планеты, но не более десятой части вида). Более тяжёлые луны увеличивают его, а изменение массы луны меняет его сразу."}},
    {{"Map", "Карта"}, {"The planet is drawn in the centre; each moon moves on a dashed ellipse (logarithmic scale, outwards from the Roche limit), counter-clockwise. Red dashed ring: Roche limit. Blue dashed ring: the stable limit. A moon with an atmosphere of 0.01 bar or more gets a coloured halo. In the N-body modes the clock is shown in days.", "Центральная планета нарисована в центре; каждая луна движется по пунктирному эллипсу (логарифмический масштаб, наружу от предела Роша) против часовой стрелки. Красное пунктирное кольцо: предел Роша. Синее пунктирное кольцо: предел устойчивости. Луна с атмосферой от 0.01 бар получает цветной ореол. В режимах N тел часы показываются в сутках."}},
    {{"Limits", "Пределы"}, {"Planet: mass 0.05-4000 ME, radius 0.1-25 RE, distance to the star 0.01-100000 AU, density 0.1-30 g/cm3. Star: luminosity 0.00001-10000000 Lsun, mass 0.08-300 Msun. The planet may not be so close to its star that the stable zone of the moons (0.49 Hill radius) falls inside the Roche limit. Changes that make the existing moons impossible regenerate the moons.", "Планета: масса 0.05-4000 ME, радиус 0.1-25 RE, расстояние до звезды 0.01-100000 а.е., плотность 0.1-30 г/см3. Звезда: светимость 0.00001-10000000 Lsun, масса 0.08-300 Msun. Планета не может быть так близко к звезде, чтобы зона устойчивости лун (0.49 радиуса Хилла) оказалась внутри предела Роша. Изменения, делающие имеющиеся луны невозможными, создают луны заново."}},
};

const GEntry GUIDE_MOONS[] = {
    {{"Overview", "Обзор"}, {"Select a moon by tapping it or its orbit. Its fields (name, mass, radius, closest and farthest distance from the planet, albedo) replace the planet fields. A moon is heated only by the light of the star at the planet's distance; tidal and internal heating are not modelled. ADD puts a new moon in the largest gap between the Roche limit and the stable zone, DEL removes the selected moon and ATM sets its atmosphere. Tap empty sky to go back to the planet.", "Выберите луну, коснувшись её или её орбиты. Её поля (имя, масса, радиус, ближайшее и дальнейшее расстояние от планеты, альбедо) заменяют поля планеты. Луну нагревает только свет звезды на расстоянии планеты; приливный и внутренний нагрев не моделируются. ДОБАВ помещает новую луну в самый большой промежуток между пределом Роша и зоной устойчивости, УДАЛ удаляет выбранную луну, АТМ задаёт её атмосферу. Коснитесь пустого неба, чтобы вернуться к планете."}},
    {{"Name", "Имя"}, {"Up to 14 characters. Latin letters, digits, space and - _ . ' are allowed and no other moon may have the same name. The map shows only the first letter next to the moon.", "До 14 символов. Допустимы латинские буквы, цифры, пробел и - _ . ', и у другой луны не может быть такого же имени. На карте рядом с луной рисуется только первая буква."}},
    {{"Mass[ML]", "Масса[ML]"}, {"Mass in lunar masses (1 ML = 7.342e22 kg). Ganymede 2.0, Io 1.2, Titan 1.8. It must be below 10% of the planet's mass; above that the pair is a double planet, not a planet with a moon.", "Масса в массах Луны (1 ML = 7.342e22 кг). Ганимед 2.0, Ио 1.2, Титан 1.8. Она должна быть меньше 10% массы планеты; иначе пара является двойной планетой, а не планетой с луной."}},
    {{"Rad [RL]", "Рад. [RL]"}, {"Radius in lunar radii (1 RL = 1737 km). Ganymede 1.5, Io 1.05, Titan 1.48. Together with the mass it fixes the density, gravity and escape velocity, and decides whether the moon is called rocky or icy.", "Радиус в радиусах Луны (1 RL = 1737 км). Ганимед 1.5, Ио 1.05, Титан 1.48. Вместе с массой он определяет плотность, гравитацию и вторую космическую скорость и решает, называется ли луна каменной или ледяной."}},
    {{"Min [Mm]", "Мин [Мм]"}, {"Closest distance to the centre of the planet in megametres (1 Mm = 1000 km); the Moon is at 384 Mm and Io at 421 Mm. It must lie outside the planet and outside its rigid-body Roche limit.", "Наименьшее расстояние до центра планеты в мегаметрах (1 Мм = 1000 км); Луна находится на 384 Мм, Ио на 421 Мм. Оно должно лежать за пределами планеты и её предела Роша для твёрдого тела."}},
    {{"Max [Mm]", "Макс [Мм]"}, {"Farthest distance. It cannot be smaller than Min and must stay inside the stable zone (0.49 Hill radius). Equal values give a circular orbit.", "Наибольшее расстояние. Оно не может быть меньше Мин и должно оставаться внутри зоны устойчивости (0.49 радиуса Хилла). Равные значения дают круговую орбиту."}},
    {{"Albedo", "Альбедо"}, {"Bond albedo, from 0 to 0.99: the fraction of the incoming starlight that the moon reflects (not the geometric albedo, which is a different quantity). Callisto 0.11 (its geometric albedo is about 0.2). A higher albedo means a colder moon.", "Альбедо Бонда от 0 до 0.99: доля падающего света звезды, которую отражает луна (не геометрическое альбедо - это другая величина). Каллисто 0.11 (её геометрическое альбедо около 0.2). Чем выше альбедо, тем холоднее луна."}},
    {{"Type", "Тип"}, {"Rocky moon (density 2.5 g/cm3 or more) or Icy moon; ', in HZ' is added when the host planet moves inside the habitable zone of its star.", "Каменная луна (плотность 2.5 г/см3 и больше) или ледяная луна; ', в ОЗ' добавляется, когда планета-хозяин движется в обитаемой зоне своей звезды."}},
    {{"Density", "Плотн."}, {"Mean density 3.344 g/cm3 * M/R^3 (lunar units). The Moon 3.34, Ganymede 1.94, Io 3.53. The allowed range for a moon is 0.3-12.", "Средняя плотность 3.344 г/см3 * M/R^3 (в лунных единицах). Луна 3.34, Ганимед 1.94, Ио 3.53. Допустимый диапазон для луны 0.3-12."}},
    {{"Gravity", "Гравит."}, {"Surface gravity GM/R^2 in m/s2 and in g. The Moon 1.62 m/s2 (0.17 g). Low gravity makes it hard to keep an atmosphere.", "Ускорение свободного падения на поверхности GM/R^2 в м/с2 и в g. Луна 1.62 м/с2 (0.17 g). При малой гравитации трудно удержать атмосферу."}},
    {{"Vesc", "Vesc"}, {"Escape velocity in km/s (the Moon 2.38, Titan 2.64).", "Вторая космическая скорость в км/с (Луна 2.38, Титан 2.64)."}},
    {{"Period", "Период"}, {"Orbital period around the planet from Kepler's third law, with the moon's own mass included, in days.", "Орбитальный период вокруг планеты по третьему закону Кеплера с учётом массы самой луны, в сутках."}},
    {{"Orbit", "Орбита"}, {"e = (Q-q)/(Q+q) is the eccentricity (maximum 0.95), a = (q+Q)/2 the semi-major axis in Mm. In the N-body modes the current (osculating) values are shown, which drift as the moons disturb each other.", "e = (Q-q)/(Q+q) - эксцентриситет (максимум 0.95), a = (q+Q)/2 - большая полуось в Мм. В режимах N тел показываются текущие (оскулирующие) значения, которые дрейфуют из-за взаимных возмущений лун."}},
    {{"Teq", "Teq"}, {"Equilibrium temperature of the moon at the distance of its planet from the star: 278.3 K * L^(1/4) * (1-A)^(1/4) / sqrt(d). Without tidal heating. The greenhouse effect of an atmosphere is added on the ATM page (Teq/Ts).", "Равновесная температура луны на расстоянии планеты от звезды: 278.3 K * L^(1/4) * (1-A)^(1/4) / sqrt(d). Без приливного нагрева. Парниковый эффект атмосферы добавляется на странице АТМ (Teq/Ts)."}},
    {{"a / Rp", "a / Rp"}, {"The semi-major axis in radii of the central planet: how far out the moon orbits compared with the size of the planet.", "Большая полуось в радиусах центральной планеты: насколько далеко движется луна по сравнению с размером планеты."}},
    {{"Dperi", "Dпери"}, {"Accumulated shift of the pericentre direction since the N-body run started (osculating orbit). The moons disturb each other and the planet's gravity field changes it; 1PN effects are tiny here, so use the x1e6 mode to see them.", "Накопленный сдвиг направления перицентра с начала расчёта N тел (оскулирующая орбита). Луны возмущают друг друга, а поле тяготения планеты меняет его; эффекты 1PN здесь крошечные, поэтому используйте режим x1e6, чтобы их увидеть."}},
    {{"Mode", "Режим"}, {"MODE switches between Kepler (unchanging ellipses, compressed time), Newton (N-body gravity: the planet and the moons attract each other and the planet circles the common centre of mass) and Newton + 1PN. In the N-body modes the clock is shown in days. A moon that crashes into the planet or leaves the Hill sphere is removed.", "РЕЖИМ переключает Кеплер (неизменные эллипсы, сжатое время), Ньютон (гравитация N тел: планета и луны притягивают друг друга, а планета движется вокруг общего центра масс) и Ньютон + 1PN. В режимах N тел часы показываются в сутках. Луна, упавшая на планету или покинувшая сферу Хилла, удаляется."}},
    {{"Buttons", "Кнопки"}, {"ADD puts a new moon in the largest gap, DEL removes the selected moon, SPEED steps through x1-x64, PAUSE freezes the motion, NEW generates the system again and RESET brings back Jupiter with the Galilean moons. SAVE stores the system in My Planetary Systems, ATM (F10) opens the atmosphere editor of the selected moon, MENU returns to the start screen, GUIDE opens this reference and EN/RU switches the language.", "ДОБАВ помещает новую луну в самый большой промежуток, УДАЛ удаляет выбранную луну, СКОР переключает x1-x64, ПАУЗА замораживает движение, НОВАЯ генерирует систему заново, а СБРОС возвращает Юпитер с галилеевыми лунами. СОХР сохраняет систему в Мои планетные системы, АТМ (F10) открывает редактор атмосферы выбранной луны, МЕНЮ возвращает на начальный экран, СПРАВ открывает этот справочник, а EN/RU переключает язык."}},
    {{"Limits", "Пределы"}, {"Moon: mass 0.00001-100 ML, radius 0.01-5 RL, distance 1-10000000 Mm, albedo 0-0.99, density 0.3-12 g/cm3. The mass must be below 10% of the planet's; the closest distance must lie outside the planet and its rigid-body Roche limit; the farthest distance inside 0.49 Hill radius; the eccentricity at most 0.95. A wrong entry is rejected with the exact field marked. The system holds up to 12 moons. If edited planet values make the existing moons impossible, the moons are regenerated.", "Луна: масса 0.00001-100 ML, радиус 0.01-5 RL, расстояние 1-10000000 Мм, альбедо 0-0.99, плотность 0.3-12 г/см3. Масса должна быть меньше 10% массы планеты; ближайшее расстояние - вне планеты и её предела Роша для твёрдого тела; дальнейшее - внутри 0.49 радиуса Хилла; эксцентриситет не больше 0.95. Неверный ввод отвергается с отметкой точного поля. В системе до 12 лун. Если изменённые параметры планеты делают имеющиеся луны невозможными, луны создаются заново."}},
};

const GEntry GUIDE_ATM[] = {
    {{"Atmos", "Атмос"}, {"Gas and surface pressure of the selected body, set on the ATM page (button ATM, key F10 or a tap on this row). (!) means the body is too small or too irradiated to keep the gas, (?) means marginal. Giants always carry an H2/He envelope. A body with an atmosphere of 0.01 bar or more gets a coloured halo on the map (thicker for higher pressure).", "Газ и давление у поверхности выбранного тела, задаются на странице АТМ (кнопка АТМ, клавиша F10 или касание этой строки). (!) значит, что тело слишком мало или слишком облучено, чтобы удержать газ, (?) - на грани. Гиганты всегда несут оболочку из H2/He. Тело с атмосферой от 0.01 бар получает цветной ореол на карте (толще при большем давлении)."}},
    {{"Teq/Ts", "Teq/Ts"}, {"Equilibrium temperature without atmosphere / surface temperature with the greenhouse effect. Ts = Teq * (1 + 0.75 tau)^(1/4) (grey atmosphere), tau = kappa * p / g, where kappa is a typical infrared opacity per kg of gas. It is tuned to Earth (+33 K), Venus (about 737 K) and Titan (about +10 K); Mars gets about +1 K. For H2/He it is a rough guess. Approximate: no water-vapour or ice-albedo feedback, no clouds, no heat transport. The albedo you enter should already include the clouds.", "Равновесная температура без атмосферы / температура поверхности с парниковым эффектом. Ts = Teq * (1 + 0.75 tau)^(1/4) (серая атмосфера), tau = kappa * p / g, где kappa - типичная непрозрачность в инфракрасном диапазоне на кг газа. Подобрана по Земле (+33 K), Венере (около 737 K) и Титану (около +10 K); Марс получает около +1 K. Для H2/He это грубая оценка. Приблизительно: нет обратных связей водяного пара и льда-альбедо, нет облаков и переноса тепла. Вводимое альбедо уже должно учитывать облака."}},
    {{"ATM page", "Страница АТМ"}, {"Pick a gas, then type the pressure or tap a preset (Mars-, Earth-, Titan- or Venus-like). When you pick a gas on an airless body, the pressure is suggested from its gravity. The result lines update at once, before you confirm. APPLY stores the choice, CANCEL or ESC discards it. UP, DOWN and TAB change the gas, ENTER applies. Giants are locked to H2/He; moons and rocky planets (below 1.75 RE) are free.", "Выберите газ, затем введите давление или коснитесь пресета (как Марс, Земля, Титан или Венера). Когда вы выбираете газ на безвоздушном теле, давление предлагается по его гравитации. Строки результата обновляются сразу, до подтверждения. ПРИНЯТЬ сохраняет выбор, ОТМЕНА или ESC отбрасывает его. ВВЕРХ, ВНИЗ и TAB меняют газ, ENTER применяет. Гиганты заблокированы на H2/He; луны и каменные планеты (меньше 1.75 RE) свободны."}},
    {{"Pressure", "Давление"}, {"Surface pressure in bar (Earth 1.013, Venus 92, Mars 0.006, Titan 1.45), range 0.0001-500. For an atmosphere with mass fraction f of the body's mass, p = f * G * M^2 / (4 pi R^4): the pressure grows with the square of the surface gravity. Generated bodies use this to get a plausible default.", "Давление у поверхности в барах (Земля 1.013, Венера 92, Марс 0.006, Титан 1.45), диапазон 0.0001-500. Для атмосферы с долей массы f от массы тела p = f * G * M^2 / (4 pi R^4): давление растёт как квадрат гравитации на поверхности. Сгенерированные тела используют это для правдоподобных значений по умолчанию."}},
    {{"Scale H", "Выс. H"}, {"Scale height H = R T / (mu g): the altitude over which the pressure falls by a factor of e (Earth 8.4 km). T is the surface temperature, for giants the equilibrium temperature. A light, hot gas in weak gravity makes a tall, extended atmosphere.", "Высота однородной атмосферы H = R T / (mu g): высота, на которой давление падает в e раз (Земля 8.4 км). T - температура поверхности, для гигантов равновесная температура. Лёгкий горячий газ при слабой гравитации даёт высокую протяжённую атмосферу."}},
    {{"Atm mass", "М атм."}, {"Mass of the atmosphere, 4 pi R^2 p / g, and its fraction of the body's mass (Earth: 5.3e18 kg, about 9e-7). The same fraction on a stronger-gravity world gives a higher pressure.", "Масса атмосферы 4 pi R^2 p / g и её доля от массы тела (Земля: 5.3e18 кг, около 9e-7). Та же доля на мире с более сильной гравитацией даёт большее давление."}},
    {{"Water", "Вода"}, {"The phase that liquid water would have at the surface temperature and pressure: the boiling curve comes from the Clausius-Clapeyron relation, the triple point is at 0.0061 bar. Below that pressure water can only be ice or vapour. It is only an indicator and assumes that water exists.", "Фаза, которую имела бы жидкая вода при температуре и давлении у поверхности: кривая кипения получена из соотношения Клапейрона-Клаузиуса, тройная точка при 0.0061 бар. Ниже этого давления вода может быть только льдом или паром. Это лишь индикатор, он предполагает, что вода есть."}},
    {{"Escape", "Утечка"}, {"Can the body keep the gas? Loss index = stellar flux / (6 S_Earth * (v_esc / 11.19 km/s)^4 * (mu / 29)^2). It follows the idea of the cosmic shoreline (Zahnle and Catling 2017, ApJ 843, 122): loss grows with the flux and falls steeply with the escape velocity; light gases escape more easily. The constant 6 and the mu dependence are a hand-tuned simplification so that Earth, Venus, Titan and Triton keep their gas while the Moon and Mercury do not. Index below 1: stable. 1-5: marginal (Ganymede-like bodies: a thin atmosphere at best). Above 5: lost. Star activity and magnetic fields are ignored; gas giants are always bound.", "Удержит ли тело газ? Индекс потерь = поток излучения звезды / (6 S_Земли * (v_esc / 11.19 км/с)^4 * (mu / 29)^2). Следует идее космического берега (Zahnle и Catling 2017, ApJ 843, 122): потери растут с потоком и круто падают с ростом скорости убегания; лёгкие газы уходят легче. Константа 6 и зависимость от mu - подобранное вручную упрощение, при котором Земля, Венера, Титан и Тритон удерживают газ, а Луна и Меркурий нет. Индекс ниже 1: устойчиво. 1-5: на грани (тела типа Ганимеда: в лучшем случае тонкая атмосфера). Выше 5: потеряна. Активность звезды и магнитные поля игнорируются; газовые гиганты всегда связаны."}},
    {{"Examples", "Примеры"}, {"Try these on a body of the right size. Earth-like (N2+O2, 1.013 bar) on the Earth gives about 288 K. Venus-like (CO2, 92 bar) on Venus gives about 735 K. Mars-like (CO2, 0.0063 bar) on Mars gives about 211 K: almost no greenhouse effect. Titan-like (N2+CH4, 1.45 bar) on a Titan-sized moon at Saturn's distance gives about 10 K above Teq. Put the same Earth-like air on a Moon-sized body at 1 AU and the loss index jumps to about 80: the atmosphere would be lost.", "Попробуйте это на теле подходящего размера. Как Земля (N2+O2, 1.013 бар) на Земле даёт около 288 K. Как Венера (CO2, 92 бар) на Венере даёт около 735 K. Как Марс (CO2, 0.0063 бар) на Марсе даёт около 211 K: парниковый эффект почти отсутствует. Как Титан (N2+CH4, 1.45 бар) на луне размером с Титан на расстоянии Сатурна даёт примерно на 10 K выше Teq. Если поместить такой же земной воздух на тело размером с Луну на 1 а.е., индекс потерь вырастет примерно до 80: атмосфера была бы потеряна."}},
};

constexpr int N_BTN = 12;
const Str BTN_NAMES[N_BTN] = {S_B_BUILD, S_B_SUN, S_B_PAUSE, S_B_NEW, S_B_ADD, S_B_DEL, S_B_SPEED, S_B_MODE, S_B_GUIDE, S_B_SAVE, S_B_ATM, S_B_MENU};

struct Layout {
    int LW = 640, LH = 360;
    bool portrait = false;
    SDL_FRect view{}, strip{}, btn[N_BTN]{};
    float fieldX = 8, fieldW = 248, dataX = 8, dataY = 122;
    float pBoxX = 88, pBoxW = 168;
    float leftW = 264;
    size_t wrapCols = 78;
    size_t errLines = 3;
};

Layout makeLayout(int LW, int LH, bool portrait) {
    Layout L;
    L.LW = LW; L.LH = LH; L.portrait = portrait;
    L.wrapCols = (size_t)((LW - 16) / 8);
    if (!portrait) {
        L.view = {264, 0, (float)(LW - 264), 296};
        L.strip = {0, 296, (float)LW, (float)(LH - 296)};
        L.fieldW = 248;
        L.dataY = 122;
        L.leftW = 264;
        L.pBoxW = 168;
        L.errLines = 3;
        for (int i = 0; i < N_BTN; ++i) L.btn[i] = {(float)(LW - 64), (float)(24 + 17 * i), 58, 15};
    } else {
        float dataY = (float)(LH - 268);
        L.view = {0, 148, (float)LW, dataY - 4 - 148};
        L.strip = {0, (float)(LH - 92), (float)LW, 92};
        L.fieldW = (float)(LW - 16);
        L.dataY = dataY;
        L.leftW = (float)LW;
        L.pBoxW = (float)(LW - 8 - 88);
        L.errLines = 5;
        for (int i = 0; i < N_BTN; ++i) L.btn[i] = {8.0f + 58.0f * (i % 6), 110.0f + 19.0f * (i / 6), 54, 16};
    }
    return L;
}

bool inRect(const SDL_FRect& r, float x, float y) {
    return x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h;
}

void drawLang(SDL_Renderer* ren, const SDL_FRect& r) {
    setCol(ren, {30, 36, 54});
    SDL_RenderFillRect(ren, &r);
    setCol(ren, {120, 130, 160});
    SDL_RenderRect(ren, &r);
    const bool ru = curLang == LANG_RU;
    const float ty = r.y + (r.h - 8) / 2 + 1;
    text(ren, r.x + 5, ty, ru ? Col{110, 118, 140} : Col{255, 210, 60}, "EN");
    text(ren, r.x + 21, ty, {110, 118, 140}, "/");
    text(ren, r.x + 29, ty, ru ? Col{255, 210, 60} : Col{110, 118, 140}, "RU");
}

void drawButton(SDL_Renderer* ren, const SDL_FRect& r, const std::string& label, Col fill, Col border, Col fg) {
    setCol(ren, fill);
    SDL_RenderFillRect(ren, &r);
    setCol(ren, border);
    SDL_RenderRect(ren, &r);
    text(ren, r.x + (r.w - (float)utf8Len(label) * 8) / 2, r.y + (r.h - 8) / 2 + 1, fg, label);
}

enum Page { PAGE_MENU = 0, PAGE_LIST, PAGE_MAIN, PAGE_GUIDE, PAGE_SAVE, PAGE_ATM };

}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window* window = nullptr;
    SDL_Renderer* ren = nullptr;
    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
#if STARFORGE_MOBILE
    flags |= SDL_WINDOW_FULLSCREEN;
#endif
    if (!SDL_CreateWindowAndRenderer("STAR FORGE", 1280, 720, flags, &window, &ren)) {
        std::fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(ren, 1);
    langInit();
#if !STARFORGE_MOBILE
    SDL_StartTextInput(window);
#endif

    std::vector<Saved> savedS = loadAll(false), savedP = loadAll(true);
    bool planetary = false;
    bool listPl = false;
    int curId = -1;
    std::string curName;
    std::string in[3] = {"1", "1", "1"};
    std::string pin[6];
    std::string saveName;
    int focus = 0;
    int sel = -1;
    uint32_t reseed = 0;
    Err err;
    Star star = build(1.0, 1.0, 1.0, reseed, true);
    bool paused = false, running = true;
    double simT = 0.0;
    double physT = 0.0;
    int speedIdx = 0, modeIdx = 0;
    int page = PAGE_MENU, guideTab = 0;
    float guideScroll = 0.0f, listScroll = 0.0f, dragY = 0.0f;
    bool dragging = false;
    int confirmDel = -1;
    std::string notice;
    Uint64 noticeUntil = 0;
    Rng addRng(777);
    int atmGas = 0;
    std::string atmIn = "1";
    float atmRowY = -100.0f;

    auto dyn = [&]() { return MODES[modeIdx].dyn; };
    auto setNotice = [&](const std::string& s) { notice = s; noticeUntil = SDL_GetTicks() + 3500; };
    auto curStr = [&]() -> std::string& { return focus < 3 ? in[focus] : (focus < 9 ? pin[focus - 3] : saveName); };
    auto simList = [&]() -> std::vector<Saved>& { return planetary ? savedP : savedS; };
    auto listRef = [&]() -> std::vector<Saved>& { return listPl ? savedP : savedS; };
    auto stopKeyboardOnPhone = [&]() {
#if STARFORGE_MOBILE
        SDL_StopTextInput(window);
#endif
    };

    auto primFromStar = [&]() {
        Prim p;
        p.name = star.pname; p.mass = star.pMassME; p.radius = star.pRadiusRE;
        p.dist = star.starDist; p.L = star.L; p.Ms = star.starM;
        return p;
    };

    auto selectPlanet = [&](int i) {
        sel = i;
        err = Err();
        if (i >= 0) {
            const Planet& p = star.planets[i];
            pin[0] = p.name;
            if (planetary) {
                pin[1] = fmt("%.6g", p.mass / ME_PER_ML);
                pin[2] = fmt("%.6g", p.radius / RE_PER_RL);
                pin[3] = fmt("%.6g", p.q / AU_PER_MM);
                pin[4] = fmt("%.6g", p.Q / AU_PER_MM);
            } else {
                pin[1] = fmt("%.6g", p.mass);
                pin[2] = fmt("%.6g", p.radius);
                pin[3] = fmt("%.6g", p.q);
                pin[4] = fmt("%.6g", p.Q);
            }
            pin[5] = fmt("%.6g", p.albedo);
            focus = 3;
        } else {
            if (planetary) {
                pin[0] = star.pname;
                pin[1] = fmt("%.6g", star.L);
                pin[2] = fmt("%.6g", star.starM);
            }
            if (focus >= 3) focus = 0;
        }
    };

    auto resync = [&]() {
        if (dyn()) initNBody(star, simT);
        updateDisplay(star, dyn());
        physT = 0.0;
    };

    auto applyStar = [&]() {
        Err e;
        double M, L, R;
        if (validate(in, M, L, R, e)) {
            star = build(M, L, R, reseed, M == 1.0 && L == 1.0 && R == 1.0 && reseed == 0);
            selectPlanet(-1);
            resync();
        } else {
            err = e;
            focus = e.field;
        }
    };

    auto applyPrimary = [&]() {
        Err e;
        Prim pr;
        if (validatePrimary(in, pin, e, pr)) {
            bool regen = false;
            star = buildPlanetary(pr, reseed, false, &star.planets, false, &regen);
            selectPlanet(-1);
            resync();
            if (regen) setNotice(TR(S_N_REGEN));
        } else {
            err = e;
            focus = e.field;
        }
    };

    auto applyPlanet = [&]() {
        if (sel < 0) return;
        Err e;
        double v[5];
        std::string nm;
        bool ok = planetary ? validateMoon(pin, star, sel, nm, v, e) : validatePlanet(pin, star, sel, nm, v, e);
        if (ok) {
            Planet& p = star.planets[sel];
            p.name = nm;
            p.mass = v[0]; p.radius = v[1]; p.q = v[2]; p.Q = v[3]; p.albedo = v[4];
            if (planetary) {
                Kind k = moonKind(p.mass, p.radius);
                if ((int)k != p.kind) { p.kind = k; p.col = moonCol(k); }
            } else {
                Kind k = kindOf(p.radius);
                if ((int)k != p.kind) { p.kind = k; p.col = kindCol(k); p.atm = -1; p.pbar = 0.0; }
            }
            double dir = std::atan2(p.y - star.sy, p.x - star.sx);
            refreshSystem(star);
            if (dyn()) { initPlanet(star, p, dir - p.w); recenter(star); }
            pin[0] = nm;
            err = Err();
        } else {
            err = e;
            focus = e.field;
        }
    };

    auto addPlanet = [&]() {
        if (star.planets.size() >= MAX_PLANETS) {
            setNotice(fmt(TR(planetary ? S_N_LIMIT_M : S_N_LIMIT_P), (int)MAX_PLANETS));
            return;
        }
        const double Rau = star.R * AU_PER_RSUN;
        const double lo = planetary ? std::max(1.5 * Rau, star.roche * 1.3) : 4.0 * Rau;
        const double hi = planetary ? star.stable * 0.9 : 5e4;
        const double step = planetary ? 1.6 : 1.8;
        std::vector<double> as;
        for (auto& p : star.planets) as.push_back(p.a);
        std::sort(as.begin(), as.end());
        double cand, bestSp = step;
        if (as.empty()) {
            cand = planetary ? std::sqrt(lo * hi) : std::max(std::sqrt(star.L), lo);
        } else {
            cand = as.back() * step;
            if (cand > hi && as.front() / step >= lo) cand = as.front() / step;
            for (size_t i = 0; i + 1 < as.size(); ++i) {
                double sp = std::sqrt(as[i + 1] / as[i]);
                if (sp > bestSp + 1e-9) { bestSp = sp; cand = std::sqrt(as[i] * as[i + 1]); }
            }
        }
        if (cand > hi || cand < lo) {
            setNotice(planetary ? TR(S_N_NOROOM_M)
                                : TR(S_N_NOROOM_P));
            return;
        }
        Planet p;
        p.q = cand * 0.97;
        p.Q = cand * 1.03;
        if (planetary) {
            p.mass = ME_PER_ML; p.radius = RE_PER_RL; p.albedo = 0.3;
            p.kind = moonKind(p.mass, p.radius);
            p.col = moonCol(p.kind);
        } else {
            if (cand < star.snow) { p.mass = 1.0; p.radius = 1.0; p.albedo = 0.3; }
            else if (cand < 4.0 * star.snow) { p.mass = 100.0; p.radius = 9.5; p.albedo = 0.35; }
            else { p.mass = 15.0; p.radius = 3.9; p.albedo = 0.3; }
            p.kind = kindOf(p.radius);
            p.col = kindCol(p.kind);
        }
        p.w = addRng.uni() * 2.0 * PI;
        p.M0 = addRng.uni() * 2.0 * PI;
        for (char ch = planetary ? 'a' : 'b'; ch <= 'z' && p.name.empty(); ++ch) {
            std::string c(1, ch);
            bool used = false;
            for (auto& q : star.planets) if (q.name == c) used = true;
            if (!used) p.name = c;
        }
        if (p.name.empty()) p.name = fmt("X%d", (int)star.planets.size());
        star.planets.push_back(p);
        refreshSystem(star);
        if (dyn()) { initPlanet(star, star.planets.back(), addRng.uni() * 2.0 * PI); recenter(star); }
        selectPlanet((int)star.planets.size() - 1);
        setNotice(TR(planetary ? S_N_ADDED_M : S_N_ADDED_P));
    };

    auto removePlanet = [&]() {
        if (sel < 0) {
            setNotice(TR(planetary ? S_N_SELDEL_M : S_N_SELDEL_P));
            return;
        }
        std::string nm = star.planets[sel].name;
        star.planets.erase(star.planets.begin() + sel);
        refreshSystem(star);
        selectPlanet(-1);
        if (dyn()) recenter(star);
        updateDisplay(star, dyn());
        setNotice(fmt(TR(S_N_REMOVED), nm.c_str()));
    };

    auto newSystem = [&](bool pl) {
        planetary = pl;
        reseed = 0;
        if (pl) {
            Prim pr;
            in[0] = fmt("%.6g", pr.mass);
            in[1] = fmt("%.6g", pr.radius);
            in[2] = fmt("%.6g", pr.dist);
            star = buildPlanetary(pr, 0, true, nullptr, false, nullptr);
        } else {
            in[0] = in[1] = in[2] = "1";
            star = build(1.0, 1.0, 1.0, 0, true);
        }
        curId = -1;
        curName.clear();
        focus = 0;
        selectPlanet(-1);
        resync();
        page = PAGE_MAIN;
    };

    auto openSystem = [&](int idx) {
        planetary = listPl;
        const Saved& s = listRef()[idx];
        reseed = 0;
        if (planetary) {
            in[0] = fmt("%.6g", s.M);
            in[1] = fmt("%.6g", s.R);
            in[2] = fmt("%.6g", s.dist);
            Prim pr;
            pr.name = s.pname; pr.mass = s.M; pr.radius = s.R; pr.dist = s.dist; pr.L = s.sL; pr.Ms = s.sM;
            star = buildPlanetary(pr, 0, false, &s.planets, true, nullptr);
        } else {
            in[0] = fmt("%.6g", s.M);
            in[1] = fmt("%.6g", s.L);
            in[2] = fmt("%.6g", s.R);
            star = build(s.M, s.L, s.R, 0, false);
            star.planets = s.planets;
            refreshSystem(star);
        }
        curId = idx;
        curName = s.name;
        focus = 0;
        selectPlanet(-1);
        resync();
        page = PAGE_MAIN;
        setNotice(fmt(TR(S_N_EDITING), s.name.c_str()));
    };

    auto deleteSaved = [&](int idx) {
        std::string nm = listRef()[idx].name;
        listRef().erase(listRef().begin() + idx);
        bool ok = saveAll(listRef(), listPl);
        if (listPl == planetary) {
            if (curId == idx) { curId = -1; curName.clear(); }
            else if (curId > idx) --curId;
        }
        setNotice(ok ? fmt(TR(S_N_DELETED), nm.c_str()) : std::string(TR(S_N_WRITE_FAIL)));
    };

    auto goMenu = [&]() {
        page = PAGE_MENU;
        err = Err();
        dragging = false;
        stopKeyboardOnPhone();
    };

    auto openSaveDialog = [&]() {
        if (curId >= 0) saveName = curName;
        else {
            for (int n = 1; n < 1000; ++n) {
                saveName = fmt(planetary ? "Planet system %d" : "System %d", n);
                bool used = false;
                for (auto& s : simList()) if (s.name == saveName) used = true;
                if (!used) break;
            }
        }
        err = Err();
        focus = 9;
        page = PAGE_SAVE;
        SDL_StopTextInput(window);
        SDL_StartTextInput(window);
    };

    auto doSave = [&]() {
        Err e;
        std::string nm;
        if (!validateSystemName(saveName, simList(), curId, e, nm)) {
            err = e;
            focus = 9;
            return;
        }
        Saved s = makeSaved(nm, star);
        int idx = -1;
        for (size_t j = 0; j < simList().size(); ++j) if (simList()[j].name == nm) idx = (int)j;
        if (idx >= 0) simList()[idx] = s;
        else { simList().push_back(s); idx = (int)simList().size() - 1; }
        curId = idx;
        curName = nm;
        bool ok = saveAll(simList(), planetary);
        err = Err();
        focus = 0;
        page = PAGE_MAIN;
        stopKeyboardOnPhone();
        setNotice(ok ? fmt(TR(S_N_SAVED), nm.c_str()) : std::string(TR(S_N_WRITE_FAIL)));
    };

    auto toggleLang = [&]() {
        langToggle();
        err = Err();
        notice.clear();
    };

    auto atmEnvelope = [&]() {
        return sel >= 0 && sel < (int)star.planets.size() && !hasSurface(star, star.planets[sel]);
    };

    auto openAtm = [&]() {
        if (sel < 0 || sel >= (int)star.planets.size()) {
            setNotice(TR(planetary ? S_N_SELATM_M : S_N_SELATM_P));
            return;
        }
        const Planet& p = star.planets[sel];
        atmGas = std::clamp(p.atm, 0, (int)N_GAS - 1);
        atmIn = p.atm > GAS_NONE ? fmt("%.6g", p.pbar) : std::string("1");
        err = Err();
        dragging = false;
        focus = 10;
        page = PAGE_ATM;
        stopKeyboardOnPhone();
    };

    auto closeAtm = [&]() {
        err = Err();
        focus = 3;
        page = PAGE_MAIN;
        stopKeyboardOnPhone();
    };

    auto pickGas = [&](int g) {
        if (atmEnvelope() || g < 0 || g >= (int)N_GAS) return;
        const Planet& p = star.planets[sel];
        if (g != GAS_NONE && atmGas == GAS_NONE) {
            double gs = GCONST * p.mass * MEARTH / std::pow(p.radius * REARTH, 2);
            atmIn = fmt("%.3g", suggestPressure(g, gs, 0.5));
        }
        atmGas = g;
        err = Err();
    };

    auto presetAtm = [&](int i) {
        if (atmEnvelope()) return;
        atmGas = ATM_PRESETS[i].gas;
        atmIn = fmt("%.4g", ATM_PRESETS[i].p);
        err = Err();
    };

    auto applyAtm = [&]() {
        if (atmEnvelope()) { closeAtm(); return; }
        Planet& p = star.planets[sel];
        if (atmGas == GAS_NONE) {
            p.atm = GAS_NONE;
            p.pbar = 0.0;
        } else {
            Err e;
            double v = 0.0;
            int lead = 0, clen = 1;
            if (!parseField(atmIn, 10, v, lead, clen, e)) { err = e; focus = 10; return; }
            if (v < PBAR_MIN || v > PBAR_MAX) {
                fail(e, 10, lead, clen, fmt(TR(S_N_PRESSURE), v, PBAR_MIN, PBAR_MAX), atmIn);
                err = e;
                focus = 10;
                return;
            }
            p.atm = atmGas;
            p.pbar = v;
        }
        std::string nm = p.name;
        closeAtm();
        setNotice(p.atm == GAS_NONE ? fmt(TR(S_N_AIRLESS), nm.c_str())
                                    : fmt(TR(S_N_ATMSET), nm.c_str(), GASES[p.atm].tag, p.pbar));
    };

    auto doButton = [&](int id) {
        switch (id) {
            case 0:
                if (focus >= 3 && sel >= 0) applyPlanet();
                else if (planetary) applyPrimary();
                else applyStar();
                if (!err.on) stopKeyboardOnPhone();
                break;
            case 1:
                reseed = 0;
                if (planetary) {
                    Prim pr;
                    in[0] = fmt("%.6g", pr.mass);
                    in[1] = fmt("%.6g", pr.radius);
                    in[2] = fmt("%.6g", pr.dist);
                    star = buildPlanetary(pr, 0, true, nullptr, false, nullptr);
                    selectPlanet(-1);
                    resync();
                } else {
                    in[0] = in[1] = in[2] = "1";
                    applyStar();
                }
                if (!err.on) stopKeyboardOnPhone();
                break;
            case 2: paused = !paused; break;
            case 3: {
                ++reseed;
                Err e;
                if (planetary) {
                    Prim pr = primFromStar();
                    if (sel < 0 && !validatePrimary(in, pin, e, pr)) { err = e; focus = e.field; break; }
                    star = buildPlanetary(pr, reseed, false, nullptr, false, nullptr);
                } else {
                    double M = star.M, L = star.L, R = star.R;
                    if (!err.on || err.field >= 3) {
                        if (!validate(in, M, L, R, e)) { err = e; focus = e.field; break; }
                    }
                    star = build(M, L, R, reseed, false);
                }
                selectPlanet(-1);
                resync();
                break;
            }
            case 4: addPlanet(); break;
            case 5: removePlanet(); break;
            case 6:
                speedIdx = (speedIdx + 1) % N_SPEEDS;
                setNotice(fmt(TR(S_N_SPEED), SPEEDS[speedIdx]));
                break;
            case 7: {
                bool was = dyn();
                modeIdx = (modeIdx + 1) % N_MODES;
                if (dyn() && !was) { initNBody(star, simT); physT = 0.0; }
                updateDisplay(star, dyn());
                setNotice(fmt(TR(S_N_MODEL), TR(MODES[modeIdx].name)));
                break;
            }
            case 8:
                page = PAGE_GUIDE;
                guideScroll = 0.0f;
                dragging = false;
                stopKeyboardOnPhone();
                break;
            case 9: openSaveDialog(); break;
            case 10: openAtm(); break;
            default: goMenu(); break;
        }
    };

    std::vector<Bg> sky;
    {
        Rng rng(12345);
        for (int i = 0; i < 170; ++i)
            sky.push_back({(float)rng.uni(), (float)rng.uni(), 80 + (int)(rng.uni() * 175), (int)(rng.uni() * 100)});
    }

    Layout lay = makeLayout(640, 360, false);
    int curLW = 0, curLH = 0, curLHv = 0;
    SDL_RendererLogicalPresentation curMode = SDL_LOGICAL_PRESENTATION_DISABLED;
    Uint64 last = SDL_GetTicks();

    while (running) {
        int ow = 0, oh = 0;
        SDL_GetRenderOutputSize(ren, &ow, &oh);
        ow = std::max(ow, 1);
        oh = std::max(oh, 1);
        bool portrait = oh > ow;
        int LW, LH;
        if (portrait) {
            LW = 360;
            LH = std::clamp((int)std::lround(360.0 * oh / ow), 600, 900);
        } else {
            LH = 360;
            LW = std::clamp((int)std::lround(360.0 * ow / oh), 640, 800);
        }
        double sc = std::min((double)ow / LW, (double)oh / LH);
        SDL_RendererLogicalPresentation mode = sc >= 1.0 ? SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
                                                         : SDL_LOGICAL_PRESENTATION_LETTERBOX;

        int mt = 0, mb = 0;
        if (portrait) {
            int ww = 1, wh = 1;
            SDL_GetWindowSize(window, &ww, &wh);
            ww = std::max(ww, 1);
            wh = std::max(wh, 1);
            SDL_Rect safe{0, 0, ww, wh};
            SDL_GetWindowSafeArea(window, &safe);
            double pxPerWin = (double)ow / ww;
            double scaleUsed = std::max(0.1, mode == SDL_LOGICAL_PRESENTATION_INTEGER_SCALE ? std::floor(sc) : sc);
            mt = std::max(MARGIN_TOP, (int)std::ceil(safe.y * pxPerWin / scaleUsed));
            mb = std::max(MARGIN_BOTTOM, (int)std::ceil((wh - safe.y - safe.h) * pxPerWin / scaleUsed));
        }
        const int LHv = LH - mt - mb;

        if (LW != curLW || LH != curLH || LHv != curLHv || mode != curMode) {
            curLW = LW; curLH = LH; curLHv = LHv; curMode = mode;
            SDL_SetRenderLogicalPresentation(ren, LW, LH, mode);
            lay = makeLayout(LW, LHv, portrait);
        }

        const SDL_FRect& view = lay.view;
        ViewGeo geo;
        geo.cx = std::floor(view.x + view.w / 2);
        geo.cy = std::floor(view.y + view.h / 2);
        geo.rmax = view.w / 2 - 10;
        geo.flat = (float)std::clamp((view.h / 2 - 14) / geo.rmax, 0.42, 0.7);
        geo.dyn = dyn();

        double offX = 0, offY = 0;
        starOffsetAU(star, simT, geo.dyn, offX, offY);
        {
            double dRef = (star.moons ? 0.01 : 1.0) * star.R * AU_PER_RSUN;
            double k = 6.0 / dRef;
            double dx = offX * k, dy = -offY * k * geo.flat;
            double lim = std::min(view.w, view.h) * 0.1, mg = std::hypot(dx, dy);
            if (mg > lim) { dx *= lim / mg; dy *= lim / mg; }
            geo.scx = geo.cx + (float)dx;
            geo.scy = geo.cy + (float)dy;
        }
        const double wobble = std::hypot(offX, offY);

        const float mbw = std::min(LW - 40.0f, 300.0f), mby = LHv * 0.50f;
        SDL_FRect mBtn[4];
        for (int i = 0; i < 4; ++i) mBtn[i] = {(LW - mbw) / 2, mby + 38.0f * i, mbw, 30};

        std::vector<Saved>& LR = listRef();
        const float ROWH = 34.0f;
        SDL_FRect lBack{LW - 68.0f, 2, 60, 15};
        SDL_FRect lArea{4, 24, (float)LW - 8, (float)LHv - 24 - 24};
        const float lMax = std::max(0.0f, (float)LR.size() * ROWH + 8 - lArea.h);
        listScroll = std::clamp(listScroll, 0.0f, lMax);
        auto rowY = [&](int i) { return lArea.y + 4 + i * ROWH - listScroll; };
        auto editRect = [&](int i) { return SDL_FRect{(float)LW - 98, rowY(i) + 7, 42, 16}; };
        auto delRect = [&](int i) { return SDL_FRect{(float)LW - 50, rowY(i) + 7, 42, 16}; };

        const float sHalf = (LW - 21) / 2.0f;
        SDL_FRect sBox{8, 64, LW - 16.0f, 16};
        SDL_FRect sBtn[2] = {{8, 92, sHalf, 18}, {13 + sHalf, 92, sHalf, 18}};

        const float aW = std::min(LW - 16.0f, 400.0f);
        const float aPW = (aW - 12.0f) / 4.0f;
        SDL_FRect aGas[N_GAS], aPre[4];
        for (int i = 0; i < (int)N_GAS; ++i) aGas[i] = {8.0f, 34.0f + 17.0f * i, LW - 16.0f, 15.0f};
        for (int i = 0; i < 4; ++i) aPre[i] = {8.0f + (aPW + 4.0f) * i, 152.0f, aPW, 15.0f};
        SDL_FRect aBox{8, 134, std::min(LW - 16.0f, 248.0f), 14};
        SDL_FRect aBtn[2] = {{LW - 132.0f, 2, 60, 15}, {LW - 68.0f, 2, 60, 15}};
        const SDL_FRect rLangMain{lay.leftW - 54.0f, 2, 50, 12};
        const SDL_FRect rLangMenu{LW - 58.0f, 4, 50, 14};
        const SDL_FRect rLangList{LW - 130.0f, 2, 56, 15};
        const SDL_FRect rLangGuide{LW - 58.0f, 1, 50, 13};
        const SDL_FRect rLangSave{LW - 58.0f, 2, 50, 14};

        const float gbw = (LW - 16 - 10) / 3.0f, gHalf = (LW - 21) / 2.0f;
        SDL_FRect gTab[3] = {{8, 16, gbw, 15}, {8 + gbw + 5, 16, gbw, 15}, {8 + 2 * (gbw + 5), 16, gbw, 15}};
        SDL_FRect gArea{4, 36, (float)LW - 8, (float)LHv - 36 - 24};
        SDL_FRect gUp{8, (float)LHv - 20, gHalf, 16}, gDown{13 + gHalf, (float)LHv - 20, gHalf, 16};
        struct GL { std::string s; Col c; float y; };
        std::vector<GL> glines;
        float gTotal = 0;
        if (page == PAGE_GUIDE) {
            const GEntry* ents;
            size_t n;
            if (!planetary && guideTab == 0) { ents = GUIDE_STARS; n = sizeof(GUIDE_STARS) / sizeof(GEntry); }
            else if (!planetary) { ents = GUIDE_PLANETS; n = sizeof(GUIDE_PLANETS) / sizeof(GEntry); }
            else if (guideTab == 0) { ents = GUIDE_PRIMARY; n = sizeof(GUIDE_PRIMARY) / sizeof(GEntry); }
            else { ents = GUIDE_MOONS; n = sizeof(GUIDE_MOONS) / sizeof(GEntry); }
            float y = 0;
            auto addEntries = [&](const GEntry* es, size_t cnt) {
                for (size_t i = 0; i < cnt; ++i) {
                    glines.push_back({es[i].term[curLang], C_TITLE, y});
                    y += 10;
                    for (auto& ln : wrap(es[i].desc[curLang], lay.wrapCols - 1)) {
                        glines.push_back({" " + ln, C_VALUE, y});
                        y += 10;
                    }
                    y += 6;
                }
            };
            addEntries(ents, n);
            if (guideTab == 1) addEntries(GUIDE_ATM, sizeof(GUIDE_ATM) / sizeof(GEntry));
            gTotal = y;
        }
        const float gMax = std::max(0.0f, gTotal - gArea.h);
        guideScroll = std::clamp(guideScroll, 0.0f, gMax);

        auto fieldBox = [&](int i) { return SDL_FRect{lay.fieldX, (float)(40 + 28 * i), lay.fieldW, 14.0f}; };
        auto planetBox = [&](int i) { return SDL_FRect{lay.pBoxX, lay.dataY + 15.0f * i, lay.pBoxW, 13.0f}; };
        const int nFields = sel >= 0 ? 9 : (planetary ? 6 : 3);
        const int nLower = sel >= 0 ? 6 : (planetary ? 3 : 0);

        auto fname = [&](int f) -> const char* {
            if (f == 9) return TR(S_FN_SYS);
            if (f == 10) return TR(S_FN_PRESS);
            if (!planetary) return TR(FIELD_NAME[f]);
            if (f < 3) return TR(TOP_PL[f]);
            return TR(sel < 0 ? PRIM_EXTRA[std::min(f - 3, 2)] : MOON_FIELD[f - 3]);
        };

        auto toView = [&](SDL_Event& e, float& x, float& y) {
            SDL_ConvertEventToRenderCoordinates(ren, &e);
            if (e.type == SDL_EVENT_MOUSE_MOTION) { x = e.motion.x; y = e.motion.y; }
            else { x = e.button.x; y = e.button.y; }
            y -= (float)mt;
        };

        auto focusField = [&](int i, const SDL_FRect& b) {
            focus = i;
            float x0, y0, x1, y1;
            SDL_RenderCoordinatesToWindow(ren, b.x, b.y + mt, &x0, &y0);
            SDL_RenderCoordinatesToWindow(ren, b.x + b.w, b.y + b.h + mt, &x1, &y1);
            SDL_Rect area{(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)};
#if STARFORGE_MOBILE
            SDL_StopTextInput(window);
#endif
            SDL_StartTextInput(window);
            SDL_SetTextInputArea(window, &area, 0);
        };

        SDL_SetRenderViewport(ren, nullptr);
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) { running = false; continue; }

            if (page == PAGE_MENU) {
                if (ev.type == SDL_EVENT_KEY_DOWN) {
                    SDL_Keycode k = ev.key.key;
                    if (k == SDLK_RETURN || k == SDLK_KP_ENTER) newSystem(false);
                    else if (k == SDLK_L) toggleLang();
                    else if (k == SDLK_ESCAPE) {
#if !STARFORGE_MOBILE
                        running = false;
#endif
                    }
                } else if (ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                    float mx, my;
                    toView(ev, mx, my);
                    if (inRect(rLangMenu, mx, my)) toggleLang();
                    else if (inRect(mBtn[0], mx, my)) newSystem(false);
                    else if (inRect(mBtn[1], mx, my)) { listPl = false; page = PAGE_LIST; listScroll = 0; confirmDel = -1; }
                    else if (inRect(mBtn[2], mx, my)) newSystem(true);
                    else if (inRect(mBtn[3], mx, my)) { listPl = true; page = PAGE_LIST; listScroll = 0; confirmDel = -1; }
                }
                continue;
            }

            if (page == PAGE_LIST) {
                switch (ev.type) {
                    case SDL_EVENT_KEY_DOWN: {
                        SDL_Keycode k = ev.key.key;
                        if (k == SDLK_ESCAPE || k == SDLK_AC_BACK) goMenu();
                        else if (k == SDLK_L) toggleLang();
                        else if (k == SDLK_DOWN) listScroll += 20;
                        else if (k == SDLK_UP) listScroll -= 20;
                        break;
                    }
                    case SDL_EVENT_MOUSE_WHEEL: listScroll -= ev.wheel.y * 30.0f; break;
                    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                        float mx, my;
                        toView(ev, mx, my);
                        bool hitDel = false;
                        if (inRect(rLangList, mx, my)) { toggleLang(); break; }
                        if (inRect(lBack, mx, my)) { goMenu(); break; }
                        if (inRect(lArea, mx, my)) {
                            bool handled = false;
                            for (int i = 0; i < (int)LR.size() && !handled; ++i) {
                                if (inRect(editRect(i), mx, my)) { openSystem(i); handled = true; }
                                else if (inRect(delRect(i), mx, my)) {
                                    handled = true;
                                    if (confirmDel == i) { deleteSaved(i); confirmDel = -1; }
                                    else confirmDel = i;
                                    hitDel = true;
                                }
                            }
                            if (!handled) { dragging = true; dragY = my; }
                        }
                        if (!hitDel && page == PAGE_LIST) confirmDel = -1;
                        break;
                    }
                    case SDL_EVENT_MOUSE_MOTION:
                        if (dragging) {
                            float mx, my;
                            toView(ev, mx, my);
                            listScroll -= my - dragY;
                            dragY = my;
                        }
                        break;
                    case SDL_EVENT_MOUSE_BUTTON_UP: dragging = false; break;
                    default: break;
                }
                continue;
            }

            if (page == PAGE_SAVE) {
                switch (ev.type) {
                    case SDL_EVENT_TEXT_INPUT:
                        for (const char* p = ev.text.text; *p; ++p) {
                            unsigned char c = (unsigned char)*p;
                            if (c >= 32 && c < 127 && saveName.size() < MAX_SYS_NAME) saveName.push_back((char)c);
                        }
                        break;
                    case SDL_EVENT_KEY_DOWN: {
                        SDL_Keycode k = ev.key.key;
                        if (k == SDLK_ESCAPE || k == SDLK_AC_BACK) { err = Err(); focus = 0; page = PAGE_MAIN; stopKeyboardOnPhone(); }
                        else if (k == SDLK_BACKSPACE) { if (!saveName.empty()) saveName.pop_back(); }
                        else if (k == SDLK_DELETE) saveName.clear();
                        else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) doSave();
                        break;
                    }
                    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                        float mx, my;
                        toView(ev, mx, my);
                        if (inRect(rLangSave, mx, my)) toggleLang();
                        else if (inRect(sBox, mx, my)) focusField(9, sBox);
                        else if (inRect(sBtn[0], mx, my)) doSave();
                        else if (inRect(sBtn[1], mx, my)) { err = Err(); focus = 0; page = PAGE_MAIN; stopKeyboardOnPhone(); }
                        break;
                    }
                    default: break;
                }
                continue;
            }

            if (page == PAGE_ATM) {
                switch (ev.type) {
                    case SDL_EVENT_TEXT_INPUT:
                        if (!atmEnvelope() && atmGas != GAS_NONE)
                            for (const char* p = ev.text.text; *p; ++p) {
                                unsigned char c = (unsigned char)*p;
                                if (c >= 32 && c < 127 && atmIn.size() < 14) atmIn.push_back((char)c);
                            }
                        break;
                    case SDL_EVENT_KEY_DOWN: {
                        SDL_Keycode k = ev.key.key;
                        if (k == SDLK_ESCAPE || k == SDLK_AC_BACK) closeAtm();
                        else if (k == SDLK_BACKSPACE) { if (!atmIn.empty()) atmIn.pop_back(); }
                        else if (k == SDLK_DELETE) atmIn.clear();
                        else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) applyAtm();
                        else if (k == SDLK_TAB || k == SDLK_DOWN) pickGas((atmGas + 1) % (int)N_GAS);
                        else if (k == SDLK_UP) pickGas((atmGas + (int)N_GAS - 1) % (int)N_GAS);
                        break;
                    }
                    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                        float mx, my;
                        toView(ev, mx, my);
                        if (inRect(aBtn[0], mx, my)) applyAtm();
                        else if (inRect(aBtn[1], mx, my)) closeAtm();
                        else {
                            bool handled = false;
                            for (int i = 0; i < (int)N_GAS && !handled; ++i)
                                if (inRect(aGas[i], mx, my)) { pickGas(i); handled = true; }
                            for (int i = 0; i < 4 && !handled; ++i)
                                if (inRect(aPre[i], mx, my)) { presetAtm(i); handled = true; }
                            if (!handled && inRect(aBox, mx, my) && !atmEnvelope() && atmGas != GAS_NONE) focusField(10, aBox);
                        }
                        break;
                    }
                    default: break;
                }
                continue;
            }

            if (page == PAGE_GUIDE) {
                switch (ev.type) {
                    case SDL_EVENT_KEY_DOWN: {
                        SDL_Keycode k = ev.key.key;
                        if (k == SDLK_ESCAPE || k == SDLK_AC_BACK || k == SDLK_F8) page = PAGE_MAIN;
                        else if (k == SDLK_L) toggleLang();
                        else if (k == SDLK_DOWN) guideScroll += 20;
                        else if (k == SDLK_UP) guideScroll -= 20;
                        else if (k == SDLK_PAGEDOWN) guideScroll += gArea.h - 20;
                        else if (k == SDLK_PAGEUP) guideScroll -= gArea.h - 20;
                        else if (k == SDLK_HOME) guideScroll = 0;
                        else if (k == SDLK_END) guideScroll = 1e9f;
                        else if (k == SDLK_TAB || k == SDLK_LEFT || k == SDLK_RIGHT) { guideTab = 1 - guideTab; guideScroll = 0; }
                        break;
                    }
                    case SDL_EVENT_MOUSE_WHEEL: guideScroll -= ev.wheel.y * 30.0f; break;
                    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                        float mx, my;
                        toView(ev, mx, my);
                        if (inRect(rLangGuide, mx, my)) toggleLang();
                        else if (inRect(gTab[0], mx, my)) { guideTab = 0; guideScroll = 0; }
                        else if (inRect(gTab[1], mx, my)) { guideTab = 1; guideScroll = 0; }
                        else if (inRect(gTab[2], mx, my)) page = PAGE_MAIN;
                        else if (inRect(gUp, mx, my)) guideScroll -= gArea.h - 20;
                        else if (inRect(gDown, mx, my)) guideScroll += gArea.h - 20;
                        else if (inRect(gArea, mx, my)) { dragging = true; dragY = my; }
                        break;
                    }
                    case SDL_EVENT_MOUSE_MOTION:
                        if (dragging) {
                            float mx, my;
                            toView(ev, mx, my);
                            guideScroll -= my - dragY;
                            dragY = my;
                        }
                        break;
                    case SDL_EVENT_MOUSE_BUTTON_UP: dragging = false; break;
                    default: break;
                }
                continue;
            }

            switch (ev.type) {
                case SDL_EVENT_TEXT_INPUT: {
                    size_t maxLen = focus == 3 ? 14 : (focus < 3 ? 24 : 18);
                    for (const char* p = ev.text.text; *p; ++p) {
                        unsigned char c = (unsigned char)*p;
                        if (c >= 32 && c < 127 && curStr().size() < maxLen) curStr().push_back((char)c);
                    }
                    break;
                }
                case SDL_EVENT_KEY_DOWN: {
                    SDL_Keycode k = ev.key.key;
                    if (k == SDLK_ESCAPE || k == SDLK_AC_BACK) goMenu();
                    else if (k == SDLK_BACKSPACE) { if (!curStr().empty()) curStr().pop_back(); }
                    else if (k == SDLK_DELETE) curStr().clear();
                    else if (k == SDLK_TAB || k == SDLK_DOWN) focus = (focus + 1) % nFields;
                    else if (k == SDLK_UP) focus = (focus + nFields - 1) % nFields;
                    else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) doButton(0);
                    else if (k == SDLK_F1) doButton(1);
                    else if (k == SDLK_F2) doButton(2);
                    else if (k == SDLK_F3) doButton(6);
                    else if (k == SDLK_F4) doButton(4);
                    else if (k == SDLK_F5) doButton(3);
                    else if (k == SDLK_F6) doButton(5);
                    else if (k == SDLK_F7) doButton(7);
                    else if (k == SDLK_F8) doButton(8);
                    else if (k == SDLK_F9) doButton(9);
                    else if (k == SDLK_F10) doButton(10);
                    break;
                }
                case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                    float mx, my;
                    toView(ev, mx, my);
                    bool handled = false;
                    if (inRect(rLangMain, mx, my)) { toggleLang(); break; }
                    for (int i = 0; i < N_BTN && !handled; ++i)
                        if (inRect(lay.btn[i], mx, my)) { doButton(i); handled = true; }
                    if (handled) break;
                    for (int i = 0; i < 3; ++i) {
                        SDL_FRect hit{0, (float)(30 + 28 * i), lay.leftW, 26};
                        if (inRect(hit, mx, my)) { focusField(i, fieldBox(i)); handled = true; }
                    }
                    if (handled) break;
                    for (int i = 0; i < nLower; ++i) {
                        SDL_FRect hit{0, lay.dataY + 15.0f * i - 1, lay.leftW, 15};
                        if (inRect(hit, mx, my)) { focusField(3 + i, planetBox(i)); handled = true; }
                    }
                    if (handled) break;
                    if (sel >= 0 && mx < lay.leftW && my >= atmRowY - 1 && my < atmRowY + 10) { openAtm(); break; }
                    if (inRect(view, mx, my)) selectPlanet(pickPlanet(star, simT, geo, mx, my));
                    break;
                }
                default: break;
            }
        }

        Uint64 now = SDL_GetTicks();
        double dt = (now - last) / 1000.0;
        last = now;
        double clock = now / 1000.0;
        if (!notice.empty() && now > noticeUntil) notice.clear();

        if (page == PAGE_MAIN) {
            if (!paused) {
                const double sp = SPEEDS[speedIdx];
                if (!dyn()) {
                    simT += dt * sp;
                } else if (!star.planets.empty()) {
                    double Pmin = 1e30, Pper = 1e30;
                    for (auto& p : star.planets) {
                        Pmin = std::min(Pmin, p.period);
                        Pper = std::min(Pper, std::sqrt(p.q * p.q * p.q / star.M));
                    }
                    double dT = Pmin / 4.0 * sp * std::min(dt, 0.05), hMax = Pper / 300.0;
                    int steps = (int)std::clamp(std::ceil(dT / hMax), 1.0, 3000.0);
                    double h = std::min(dT / steps, hMax);
                    advance(star, h, steps, MODES[modeIdx].boost);
                    physT += h * steps;
                }
            }
            if (dyn()) {
                const double Rau = star.R * AU_PER_RSUN;
                const double limit = star.moons ? star.hill : 1e5;
                for (int i = (int)star.planets.size() - 1; i >= 0; --i) {
                    double r = std::hypot(star.planets[i].x - star.sx, star.planets[i].y - star.sy);
                    if (r > limit || r < Rau) {
                        const Str vs = r < Rau ? (star.moons ? S_N_CRASH_M : S_N_CRASH_P)
                                               : (star.moons ? S_N_LEFT_M : S_N_EJECT_P);
                        setNotice(fmt(TR(vs), star.planets[i].name.c_str()));
                        star.planets.erase(star.planets.begin() + i);
                        if (sel == i) selectPlanet(-1);
                        else if (sel > i) --sel;
                        refreshSystem(star);
                        recenter(star);
                    }
                }
            }
            updateDisplay(star, dyn());
        }

        SDL_Rect vp{0, mt, LW, LHv};
        SDL_SetRenderViewport(ren, &vp);

        auto drawSky = [&](const SDL_FRect& area) {
            for (auto& b : sky) {
                double tw = 0.65 + 0.35 * std::sin(clock * 2.0 + b.ph);
                int v = std::min((int)(b.br * tw) / 64 * 64 + 40, 255);
                SDL_SetRenderDrawColor(ren, (Uint8)v, (Uint8)v, (Uint8)std::min(255, v + 25), 255);
                SDL_FRect px{std::floor(area.x + 3 + b.fx * (area.w - 6)), std::floor(area.y + 3 + b.fy * (area.h - 6)), 1, 1};
                SDL_RenderFillRect(ren, &px);
            }
        };

        auto drawError = [&]() {
            const SDL_FRect& strip = lay.strip;
            setCol(ren, {30, 8, 10});
            SDL_RenderFillRect(ren, &strip);
            setCol(ren, C_ERR);
            SDL_RenderRect(ren, &strip);
            text(ren, 8, strip.y + 3, C_ERR, fmt(TR(S_ERR_HDR), err.field + 1, fname(err.field), err.pos + 1));
            auto lines = wrap(err.msg, lay.wrapCols);
            float y = strip.y + 13;
            for (size_t i = 0; i < lines.size() && i < lay.errLines; ++i, y += 10) text(ren, 8, y, C_VALUE, lines[i]);
            float iy = lay.portrait ? strip.y + 13 + 10.0f * (float)lay.errLines + 2 : strip.y + 44;
            text(ren, 8, iy, C_VALUE, "> " + err.shown);
            text(ren, 8, iy + 9, C_ERR, std::string(2 + (size_t)err.pos, ' ') + std::string((size_t)err.len, '^'));
        };

        if (page == PAGE_MENU) {
            setCol(ren, {4, 4, 14});
            SDL_RenderClear(ren);
            drawSky({0, 0, (float)LW, (float)LHv});
            const char* title = "STAR FORGE";
            SDL_SetRenderScale(ren, 2.0f, 2.0f);
            text(ren, ((float)LW - 160.0f) / 4.0f, 7, C_TITLE, title);
            SDL_SetRenderScale(ren, 1.0f, 1.0f);
            const char* sub = TR(S_M_SUB);
            text(ren, ((float)LW - (float)utf8LenC(sub) * 8) / 2, 34, C_LABEL, sub);
            drawLang(ren, rLangMenu);

            const float dcx = std::floor(LW / 2.0f), dcy = std::floor(50 + (mby - 62) / 2.0f);
            const Col sunc = blackbody(5772);
            dither(ren, (int)dcx, (int)dcy, 16, 1, mul(sunc, 0.35));
            dither(ren, (int)dcx, (int)dcy, 12, 0, mul(sunc, 0.55));
            disc(ren, dcx, dcy, 8, sunc);
            static const float RR[3] = {34, 56, 80};
            static const Col PC[3] = {{175, 140, 105}, {60, 150, 225}, {225, 170, 100}};
            for (int i = 0; i < 3; ++i) {
                ring(ren, dcx, dcy, RR[i], 0.4f, 5.0f, {55, 60, 85});
                double a = clock * (1.4 - 0.4 * i) + i * 2.1;
                disc(ren, dcx + (float)(std::cos(a) * RR[i]), dcy - (float)(std::sin(a) * RR[i] * 0.4), 2 + i, PC[i]);
            }

            drawButton(ren, mBtn[0], TR(S_M_NEW_ST), Col{28, 38, 72}, C_FOCUS, C_FOCUS);
            drawButton(ren, mBtn[1], fmt(TR(S_M_MY_ST), (int)savedS.size()), Col{28, 38, 72}, C_BORDER, C_VALUE);
            drawButton(ren, mBtn[2], TR(S_M_NEW_PL), Col{28, 38, 72}, C_FOCUS, C_FOCUS);
            drawButton(ren, mBtn[3], fmt(TR(S_M_MY_PL), (int)savedP.size()), Col{28, 38, 72}, C_BORDER, C_VALUE);
            std::string foot = STARFORGE_MOBILE ? TR(S_M_FOOT_MOB) : TR(S_M_FOOT_PC);
            text(ren, ((float)LW - (float)utf8Len(foot) * 8) / 2, (float)LHv - 14, C_DIM, foot);
            SDL_RenderPresent(ren);
            continue;
        }

        if (page == PAGE_LIST) {
            setCol(ren, C_PANEL);
            SDL_RenderClear(ren);
            text(ren, 8, 6, C_TITLE, listPl ? TR(S_L_TITLE_PL) : TR(S_L_TITLE_ST));
            drawButton(ren, lBack, TR(S_BACK), Col{70, 30, 30}, C_BORDER, C_VALUE);
            drawLang(ren, rLangList);
            setCol(ren, {4, 5, 12});
            SDL_RenderFillRect(ren, &lArea);
            setCol(ren, C_BORDER);
            SDL_RenderRect(ren, &lArea);
            SDL_Rect clipR{(int)lArea.x + 1, (int)lArea.y + 1, (int)lArea.w - 2, (int)lArea.h - 2};
            SDL_SetRenderClipRect(ren, &clipR);
            if (LR.empty()) {
                float y = lArea.y + 10;
                std::string msg = listPl ? TR(S_L_EMPTY_PL)
                                         : TR(S_L_EMPTY_ST);
                for (auto& ln : wrap(msg, lay.wrapCols - 2)) {
                    text(ren, lArea.x + 8, y, C_DIM, ln);
                    y += 10;
                }
            }
            const size_t cols = (size_t)std::max(8, (LW - 112) / 8);
            for (int i = 0; i < (int)LR.size(); ++i) {
                float y = rowY(i);
                if (y + ROWH < lArea.y || y > lArea.y + lArea.h) continue;
                SDL_FRect row{lArea.x + 3, y, lArea.w - 6, ROWH - 4};
                setCol(ren, {14, 18, 36});
                SDL_RenderFillRect(ren, &row);
                setCol(ren, (listPl == planetary && i == curId) ? C_FOCUS : C_BORDER);
                SDL_RenderRect(ren, &row);
                text(ren, lArea.x + 10, y + 5, C_TITLE, clip(LR[i].name, cols));
                text(ren, lArea.x + 10, y + 16, C_DIM, clip(summaryOf(LR[i], listPl), cols));
                drawButton(ren, editRect(i), TR(S_L_EDIT), Col{28, 38, 72}, C_BORDER, C_VALUE);
                bool sure = confirmDel == i;
                drawButton(ren, delRect(i), sure ? TR(S_L_SURE) : TR(S_L_DEL), sure ? Col{110, 30, 30} : Col{70, 30, 30}, sure ? C_ERR : C_BORDER,
                           sure ? C_FOCUS : C_VALUE);
            }
            SDL_SetRenderClipRect(ren, nullptr);
            if (lMax > 0) {
                float th = std::max(12.0f, lArea.h * lArea.h / (lArea.h + lMax));
                SDL_FRect bar{lArea.x + lArea.w - 3, lArea.y + (lArea.h - th) * (listScroll / lMax), 2, th};
                setCol(ren, C_LABEL);
                SDL_RenderFillRect(ren, &bar);
            }
            if (!notice.empty()) text(ren, 8, (float)LHv - 18, C_FOCUS, clip(notice, lay.wrapCols));
            else text(ren, 8, (float)LHv - 18, C_DIM, clip(TR(S_L_HINT), lay.wrapCols));
            SDL_RenderPresent(ren);
            continue;
        }

        if (page == PAGE_SAVE) {
            setCol(ren, C_PANEL);
            SDL_RenderClear(ren);
            text(ren, 8, 6, C_TITLE, planetary ? TR(S_S_TITLE_PL) : TR(S_S_TITLE_ST));
            drawLang(ren, rLangSave);
            text(ren, 8, 46, C_LABEL, fmt(TR(S_S_PROMPT), (int)MAX_SYS_NAME));
            setCol(ren, {4, 5, 12});
            SDL_RenderFillRect(ren, &sBox);
            bool bad = err.on && err.field == 9;
            setCol(ren, bad ? C_ERR : C_FOCUS);
            SDL_RenderRect(ren, &sBox);
            text(ren, sBox.x + 4, sBox.y + 4, bad ? C_ERR : C_VALUE, saveName);
            if ((now / 400) & 1) text(ren, sBox.x + 4 + (float)saveName.size() * 8, sBox.y + 4, C_FOCUS, "_");
            drawButton(ren, sBtn[0], TR(S_S_SAVE), Col{60, 70, 20}, C_FOCUS, C_FOCUS);
            drawButton(ren, sBtn[1], TR(S_S_CANCEL), Col{70, 30, 30}, C_BORDER, C_VALUE);
            float y = 124;
            std::string hint = curId >= 0 ? fmt(TR(S_S_HINT_OVR), curName.c_str())
                                          : std::string(TR(S_S_HINT_NEW));
            for (auto& ln : wrap(hint, lay.wrapCols)) { text(ren, 8, y, C_LABEL, ln); y += 10; }
            for (auto& ln : wrap(TR(S_S_ALLOWED), lay.wrapCols)) { text(ren, 8, y, C_DIM, ln); y += 10; }
            if (err.on) drawError();
            SDL_RenderPresent(ren);
            continue;
        }

        if (page == PAGE_ATM && (sel < 0 || sel >= (int)star.planets.size())) page = PAGE_MAIN;
        if (page == PAGE_ATM) {
            const Planet& ap = star.planets[sel];
            const bool env = !hasSurface(star, ap);
            const int gasShown = env ? (int)GAS_H2HE : atmGas;
            double pv = env ? 1.0 : 0.0;
            bool pOk = env;
            if (!env && gasShown != GAS_NONE) {
                Err tmp;
                int ld = 0, cl = 0;
                pOk = parseField(atmIn, 10, pv, ld, cl, tmp) && pv >= PBAR_MIN && pv <= PBAR_MAX;
            }
            const AtmInfo ai = atmInfo(star, ap, gasShown, pOk ? pv : 0.0);
            const bool canEdit = !env && gasShown != GAS_NONE;

            setCol(ren, C_PANEL);
            SDL_RenderClear(ren);
            text(ren, 8, 6, C_TITLE, TR(S_A_TITLE) + clip(ap.name, 14));
            drawButton(ren, aBtn[0], TR(S_A_APPLY), Col{60, 70, 20}, C_FOCUS, C_FOCUS);
            drawButton(ren, aBtn[1], TR(S_S_CANCEL), Col{70, 30, 30}, C_BORDER, C_VALUE);
            text(ren, 8, 20, C_LABEL, clip(fmt(TR(S_A_INFO), ai.g, ai.vesc, ai.flux), lay.wrapCols));

            for (int i = 0; i < (int)N_GAS; ++i) {
                const SDL_FRect& r = aGas[i];
                const bool on = gasShown == i;
                setCol(ren, on ? Col{40, 52, 20} : Col{14, 18, 36});
                SDL_RenderFillRect(ren, &r);
                setCol(ren, on ? C_FOCUS : C_BORDER);
                SDL_RenderRect(ren, &r);
                text(ren, r.x + 6, r.y + 4, env ? C_DIM : (on ? C_FOCUS : C_VALUE), fmt("%s %s", on ? "(*)" : "( )", TR(GASES[i].name)));
                if (i != GAS_NONE) {
                    SDL_FRect sw{r.x + r.w - 14, r.y + 4, 8, 8};
                    setCol(ren, GASES[i].col);
                    SDL_RenderFillRect(ren, &sw);
                }
            }

            std::string plabel = env ? TR(S_A_PL_ENV)
                                     : (gasShown == GAS_NONE ? TR(S_A_PL_NONE)
                                                             : fmt(TR(S_A_PL_EDIT), PBAR_MIN, PBAR_MAX));
            text(ren, 8, 124, C_LABEL, plabel);
            setCol(ren, {4, 5, 12});
            SDL_RenderFillRect(ren, &aBox);
            const bool badP = err.on && err.field == 10;
            setCol(ren, badP ? C_ERR : (canEdit ? C_FOCUS : C_BORDER));
            SDL_RenderRect(ren, &aBox);
            text(ren, aBox.x + 4, aBox.y + 3, badP ? C_ERR : (canEdit ? C_VALUE : C_DIM),
                 env ? std::string("1") : (canEdit ? atmIn : std::string("-")));
            if (canEdit && ((now / 400) & 1)) text(ren, aBox.x + 4 + (float)atmIn.size() * 8, aBox.y + 3, C_FOCUS, "_");
            for (int i = 0; i < 4; ++i)
                drawButton(ren, aPre[i], TR(ATM_PRESETS[i].name), env ? Col{18, 22, 40} : Col{28, 38, 72}, C_BORDER, env ? C_DIM : C_VALUE);

            struct AL { std::string k, v; Col c; };
            std::vector<AL> al;
            std::string note;
            if (env) {
                al.push_back({TR(S_R_TYPE), TR(S_A_ENV), C_VALUE});
                al.push_back({"Teq:", fmt("%.0f K (%.0f C)", ap.teq, ap.teq - 273.15), C_VALUE});
                al.push_back({TR(S_A_SCALEH), fmt(TR(S_A_SCALEH_TEQ), ai.H / 1000.0), C_VALUE});
                note = TR(S_A_NOTE_ENV);
            } else if (gasShown == GAS_NONE) {
                al.push_back({TR(S_A_SURFT), fmt("%.0f K (%.0f C) = Teq", ap.teq, ap.teq - 273.15), C_VALUE});
                note = TR(S_A_NOTE_AIRLESS);
            } else if (!pOk) {
                al.push_back({TR(S_A_ERR), fmt(TR(S_A_ERRMSG), PBAR_MIN, PBAR_MAX), C_ERR});
            } else {
                static const Str VT[3] = {S_A_VT_OK, S_A_VT_MARG, S_A_VT_LOST};
                static const Col VC[3] = {{60, 200, 90}, C_FOCUS, C_ERR};
                al.push_back({TR(S_A_SURFT), fmt("%.0f K (%.0f C)  %+.0f K", ai.ts, ai.ts - 273.15, ai.ts - ap.teq), C_FOCUS});
                al.push_back({"Teq:", fmt(TR(S_A_TEQ_NOATM), ap.teq), C_VALUE});
                al.push_back({TR(S_A_IRTAU), fmt(TR(S_A_TAU_VAL), ai.tau), C_VALUE});
                al.push_back({TR(S_A_SCALEH), fmt(TR(S_A_SCALEH_VAL), ai.H / 1000.0), C_VALUE});
                al.push_back({TR(S_A_MASS), fmt(TR(star.moons ? S_A_MASSV_M : S_A_MASSV_P), ai.matm, ai.frac), C_VALUE});
                al.push_back({TR(S_A_WATER), waterPhase(ai.ts, pv), C_VALUE});
                al.push_back({TR(S_A_ESC), fmt(TR(S_A_ESCV), TR(VT[ai.verdict]), ai.q), VC[ai.verdict]});
                if (ai.verdict == 0) note = TR(S_A_NOTE_OK);
                else if (ai.verdict == 1) note = TR(S_A_NOTE_MARG);
                else note = TR(star.moons ? S_A_NOTE_LOST_M : S_A_NOTE_LOST_P);
                if (ai.ts > 1400.0) note += TR(S_A_NOTE_HOT);
            }
            float ry = 174;
            for (auto& l : al) {
                text(ren, 8, ry, C_LABEL, pad(l.k, 9));
                text(ren, 80, ry, l.c, l.v);
                ry += 10;
            }
            ry += 4;
            for (auto& ln : wrap(note, lay.wrapCols - 1)) {
                text(ren, 8, ry, C_DIM, ln);
                ry += 10;
            }
            if (err.on) drawError();
            SDL_RenderPresent(ren);
            continue;
        }

        if (page == PAGE_GUIDE) {
            setCol(ren, C_PANEL);
            SDL_RenderClear(ren);
            text(ren, 8, 4, C_TITLE, TR(S_GP_TITLE));
            drawLang(ren, rLangGuide);
            for (int i = 0; i < 2; ++i) {
                bool on = guideTab == i;
                const char* lb = planetary ? (i == 0 ? TR(S_GP_PLANET) : TR(S_GP_MOONS)) : (i == 0 ? TR(S_GP_STARS) : TR(S_GP_PLANETS));
                drawButton(ren, gTab[i], lb, on ? Col{60, 70, 20} : Col{28, 38, 72}, on ? C_FOCUS : C_BORDER, on ? C_FOCUS : C_VALUE);
            }
            drawButton(ren, gTab[2], TR(S_BACK), Col{70, 30, 30}, C_BORDER, C_VALUE);
            setCol(ren, {4, 5, 12});
            SDL_RenderFillRect(ren, &gArea);
            setCol(ren, C_BORDER);
            SDL_RenderRect(ren, &gArea);
            SDL_Rect clipR{(int)gArea.x + 1, (int)gArea.y + 1, (int)gArea.w - 2, (int)gArea.h - 2};
            SDL_SetRenderClipRect(ren, &clipR);
            for (auto& g : glines) {
                float y = gArea.y + 4 + g.y - guideScroll;
                if (y + 8 >= gArea.y && y <= gArea.y + gArea.h) text(ren, gArea.x + 4, y, g.c, g.s);
            }
            SDL_SetRenderClipRect(ren, nullptr);
            if (gMax > 0) {
                float th = std::max(12.0f, gArea.h * gArea.h / gTotal);
                SDL_FRect bar{gArea.x + gArea.w - 3, gArea.y + (gArea.h - th) * (guideScroll / gMax), 2, th};
                setCol(ren, C_LABEL);
                SDL_RenderFillRect(ren, &bar);
            }
            drawButton(ren, gUp, TR(S_GP_UP), Col{28, 38, 72}, C_BORDER, C_VALUE);
            drawButton(ren, gDown, TR(S_GP_DOWN), Col{28, 38, 72}, C_BORDER, C_VALUE);
            SDL_RenderPresent(ren);
            continue;
        }

        setCol(ren, C_PANEL);
        SDL_RenderClear(ren);
        text(ren, 8, 4, C_TITLE, clip(curId >= 0 ? (planetary ? TR(S_T_PLANETARY) : TR(S_T_SYSTEM)) + curName
                                                 : std::string(planetary ? "PLANET FORGE" : "STAR FORGE"),
                                      (size_t)std::max(8.0f, (lay.leftW - 62.0f) / 8)));
        drawLang(ren, rLangMain);
        text(ren, 8, 14, C_LABEL, planetary ? TR(S_T_SUB_PL) : TR(S_T_SUB_ST));

        for (int i = 0; i < 3; ++i) {
            float y = (float)(30 + 28 * i);
            text(ren, 8, y, C_LABEL, fmt("%d. %s", i + 1, TR(planetary ? TOP_PL[i] : FIELD_NAME[i])));
            SDL_FRect box = fieldBox(i);
            setCol(ren, {4, 5, 12});
            SDL_RenderFillRect(ren, &box);
            bool bad = err.on && err.field == i;
            setCol(ren, bad ? C_ERR : (focus == i ? C_FOCUS : C_BORDER));
            SDL_RenderRect(ren, &box);
            text(ren, box.x + 4, y + 13, bad ? C_ERR : C_VALUE, in[i]);
            if (focus == i && ((now / 400) & 1))
                text(ren, box.x + 4 + (float)in[i].size() * 8, y + 13, C_FOCUS, "_");
        }

        auto drawLowerField = [&](int i, const char* label, Col labelCol) {
            SDL_FRect b = planetBox(i);
            text(ren, lay.dataX, b.y + 3, labelCol, label);
            setCol(ren, {4, 5, 12});
            SDL_RenderFillRect(ren, &b);
            bool bad = err.on && err.field == 3 + i;
            setCol(ren, bad ? C_ERR : (focus == 3 + i ? C_FOCUS : C_BORDER));
            SDL_RenderRect(ren, &b);
            text(ren, b.x + 4, b.y + 3, bad ? C_ERR : C_VALUE, pin[i]);
            if (focus == 3 + i && ((now / 400) & 1))
                text(ren, b.x + 4 + (float)pin[i].size() * 8, b.y + 3, C_FOCUS, "_");
        };

        std::vector<std::pair<std::string, std::string>> rows;
        float ty = lay.dataY;
        float pitch = 10.0f;
        auto tempRows = [&](const Planet& p) {
            AtmInfo ai = atmInfo(star, p, p.atm, p.pbar);
            if (p.atm > GAS_NONE && ai.surface)
                rows.push_back({"Teq/Ts:", fmt("%.0f / %.0f K (%.0f C)", p.teq, ai.ts, ai.ts - 273.15)});
            else
                rows.push_back({"Teq:", fmt("%.0f K (%.0f C)", p.teq, p.teq - 273.15)});
        };
        auto atmRow = [&](const Planet& p) {
            AtmInfo ai = atmInfo(star, p, p.atm, p.pbar);
            std::string v;
            if (!ai.surface) v = TR(S_V_ENV);
            else if (p.atm <= GAS_NONE) v = TR(S_V_AIRLESS);
            else v = fmt(TR(S_V_ATM), GASES[p.atm].tag, p.pbar, ai.verdict == 2 ? " (!)" : (ai.verdict == 1 ? " (?)" : ""));
            rows.push_back({TR(S_R_ATMOS), v});
        };
        if (sel < 0 && !planetary) {
            rows.push_back({TR(S_R_CLASS), star.cls});
            rows.push_back({TR(S_R_TYPE), TR(star.kindId)});
            rows.push_back({"Teff:", fmt("%.0f K", star.T)});
            rows.push_back({TR(S_R_LUM), fmt(TR(S_FM_W), star.Lw)});
            rows.push_back({TR(S_R_RADIUS), fmt(TR(S_FM_KM_E), star.Rkm)});
            rows.push_back({TR(S_R_MASS), fmt(TR(S_FM_KG_E), star.Mkg)});
            rows.push_back({TR(S_R_DENS), fmt(TR(S_FM_GCM3_3G), star.rho)});
            rows.push_back({"log g:", fmt(TR(S_FM_CGS), star.logg)});
            rows.push_back({"Vesc:", fmt(TR(S_FM_KMS_1), star.vesc)});
            rows.push_back({TR(S_R_TCORE), star.kindId == S_ST_MS ? fmt("%.2e K", star.Tc) : std::string(TR(S_V_NA_EVOLVED))});
            rows.push_back({TR(S_R_MSLIFE), star.M < 0.8 ? std::string(TR(S_V_GT_LIFE)) : lifeStr(star.life)});
            rows.push_back({"Mbol:", fmt(TR(S_FM_MAG), star.mbol)});
            rows.push_back({TR(S_R_PEAK), fmt(TR(S_FM_NM), star.peak, star.peak < 380 ? TR(S_V_UV) : (star.peak > 750 ? TR(S_V_IR) : TR(S_V_VISIBLE)))});
            rows.push_back({TR(S_R_HZ), fmt(TR(S_FM_HZ), star.hzIn, star.hzOut, star.hzExtrap ? "*" : "")});
            rows.push_back({TR(S_R_SNOW), fmt(TR(S_FM_AU_2), star.snow)});
            rows.push_back({TR(S_R_FATE), TR(star.fateId)});
            rows.push_back({TR(S_R_PLANETS), fmt(TR(S_FM_INHZ_CNT), (int)star.planets.size(), star.nHz)});
        } else if (sel < 0) {
            static const Str PRL[3] = {S_PL_NAME, S_PRL_L, S_PRL_M};
            for (int i = 0; i < 3; ++i) drawLowerField(i, TR(PRL[i]), i == 0 ? C_TITLE : C_LABEL);
            double g = GCONST * star.Mkg / std::pow(star.R * RSUN, 2);
            rows.push_back({TR(S_R_TYPE), TR(star.kindId)});
            rows.push_back({TR(S_R_DENS), fmt(TR(S_FM_GCM3_2), star.rho)});
            rows.push_back({TR(S_R_GRAV), fmt(TR(S_FM_G_2), g, g / 9.80665)});
            rows.push_back({"Vesc:", fmt(TR(S_FM_KMS_2), star.vesc)});
            rows.push_back({TR(S_R_HILL), fmt(TR(S_FM_MM_0), star.hill / AU_PER_MM)});
            rows.push_back({TR(S_R_STABLE), fmt(TR(S_FM_MM_0), star.stable / AU_PER_MM)});
            rows.push_back({TR(S_R_ROCHE), fmt(TR(S_FM_MM_0), star.roche / AU_PER_MM)});
            rows.push_back({TR(S_R_ROCHER), fmt(TR(S_FM_MM_0), star.rocheRigid / AU_PER_MM)});
            rows.push_back({TR(S_R_MOONS), fmt("%d", (int)star.planets.size())});
            ty = lay.dataY + 50;
        } else {
            const Planet& p = star.planets[sel];
            static const Str PL_STAR[6] = {S_PL_NAME, S_PL_MASS, S_PL_RAD, S_PL_MIN, S_PL_MAX, S_PL_ALB};
            static const Str PL_MOON[6] = {S_PL_NAME, S_PL_MASSM, S_PL_RADM, S_PL_MINM, S_PL_MAXM, S_PL_ALB};
            for (int i = 0; i < 6; ++i) drawLowerField(i, TR(planetary ? PL_MOON[i] : PL_STAR[i]), i == 0 ? C_TITLE : C_LABEL);
            double rho = 5.514 * p.mass / (p.radius * p.radius * p.radius);
            double g = GCONST * p.mass * MEARTH / std::pow(p.radius * REARTH, 2);
            double vesc = std::sqrt(2.0 * GCONST * p.mass * MEARTH / (p.radius * REARTH)) / 1000.0;
            if (planetary) {
                bool inHz = star.starDist >= star.hzIn && star.starDist <= star.hzOut;
                rows.push_back({TR(S_R_TYPE), std::string(moonKindName(p.kind)) + (inHz ? TR(S_V_INHZ) : "")});
                rows.push_back({TR(S_R_DENS), fmt(TR(S_FM_GCM3_2), rho)});
                rows.push_back({TR(S_R_GRAV), fmt(TR(S_FM_G_3), g, g / 9.80665)});
                rows.push_back({"Vesc:", fmt(TR(S_FM_KMS_3), vesc)});
                rows.push_back({TR(S_R_PERIOD), fmt(TR(S_FM_DAYS_3), p.period * 365.25)});
                rows.push_back({TR(S_R_ORBIT), fmt(TR(S_FM_ORB_MM), p.oe, p.oa / AU_PER_MM)});
                tempRows(p);
                atmRow(p);
                if (dyn()) rows.push_back({TR(S_R_DPERI), angStr(p.wacc * 180.0 / PI)});
                else rows.push_back({"a / Rp:", fmt("%.1f", p.oa / (star.R * AU_PER_RSUN))});
            } else {
                bool inHz = p.deff >= star.hzIn && p.deff <= star.hzOut;
                rows.push_back({TR(S_R_TYPE), std::string(kindName(p.kind)) + (inHz ? TR(S_V_INHZ) : "")});
                rows.push_back({TR(S_R_DENS), fmt(TR(S_FM_GCM3_2), rho)});
                rows.push_back({TR(S_R_GRAV), fmt(TR(S_FM_G_2), g, g / 9.80665)});
                rows.push_back({"Vesc:", fmt(TR(S_FM_KMS_2), vesc)});
                rows.push_back({TR(S_R_YEAR), p.period < 1.0 ? fmt(TR(S_FM_DAYS_1), p.period * 365.25) : fmt(TR(S_FM_YR_2), p.period)});
                rows.push_back({TR(S_R_ORBIT), fmt(TR(S_FM_ORB_AU), p.oe, p.oa)});
                tempRows(p);
                atmRow(p);
                if (dyn()) rows.push_back({TR(S_R_DPERI), angStr(p.wacc * 180.0 / PI)});
                else rows.push_back({"Teq q/Q:", fmt("%.0f / %.0f K", teqAt(star.L, p.albedo, p.q), teqAt(star.L, p.albedo, p.Q))});
            }
            ty = lay.dataY + 92;
            pitch = lay.portrait ? 10.0f : 9.0f;
        }
        atmRowY = -100.0f;
        size_t cap = (size_t)std::max(1.0f, std::floor((lay.strip.y - 1.0f - ty - 8.0f) / pitch) + 1.0f);
        size_t over = rows.size() > cap ? rows.size() - cap : 0;
        size_t r0 = 0;
        float col2X = 0.0f;
        bool twoCol = false;
        if (over > 0 && over <= cap) {
            float best = 1e9f;
            for (size_t s0 = 0; s0 + over <= cap; ++s0) {
                float e = 0.0f;
                for (size_t k = 0; k < over; ++k) e = std::max(e, 64.0f + 8.0f * (float)utf8Len(rows[s0 + k].second));
                if (e < best) { best = e; r0 = s0; }
            }
            float w2 = 0.0f;
            for (size_t k = 0; k < over; ++k)
                w2 = std::max(w2, 8.0f * (float)(utf8Len(rows[cap + k].first) + 1) + 8.0f * (float)utf8Len(rows[cap + k].second));
            col2X = lay.dataX + best + 12.0f;
            twoCol = col2X + w2 <= (float)lay.LW - 2.0f;
        }
        if (over > 0 && !twoCol) {
            pitch = std::max(8.0f, std::floor((lay.strip.y - 1.0f - ty - 8.0f) / (float)(rows.size() - 1)));
            cap = rows.size();
        }
        for (size_t i = 0; i < rows.size(); ++i) {
            const bool right = twoCol && i >= cap;
            const float x = right ? col2X : lay.dataX;
            const float y = ty + (right ? (float)(r0 + (i - cap)) : (float)i) * pitch;
            if (!right && rows[i].first == TR(S_R_ATMOS)) atmRowY = y;
            text(ren, x, y, C_LABEL, right ? rows[i].first : pad(rows[i].first, 8));
            text(ren, x + (right ? 8.0f * (float)(utf8Len(rows[i].first) + 1) : 64.0f), y, C_VALUE, rows[i].second);
        }
        ty += pitch * (float)rows.size();
        if (!lay.portrait) {
            setCol(ren, C_BORDER);
            SDL_FRect panel{0, 0, 264, 296};
            SDL_RenderRect(ren, &panel);
        }

        setCol(ren, {3, 3, 12});
        SDL_RenderFillRect(ren, &view);
        setCol(ren, C_BORDER);
        SDL_RenderRect(ren, &view);
        drawSky(view);

        setCol(ren, {110, 120, 150});
        SDL_RenderLine(ren, geo.cx - 4, geo.cy, geo.cx + 4, geo.cy);
        SDL_RenderLine(ren, geo.cx, geo.cy - 4, geo.cx, geo.cy + 4);

        const float cx = geo.scx, cy = geo.scy;
        for (size_t i = 0; i < star.planets.size(); ++i)
            if ((int)i != sel) orbitRing(ren, star, star.planets[i], geo, 6.0f, {55, 60, 85});
        if (star.moons) {
            if (star.roche >= star.mapMin && star.roche <= star.mapMax)
                ring(ren, cx, cy, (float)orbitPx(star, star.roche, geo.rmax), geo.flat, 4.0f, {200, 70, 70});
            if (star.stable >= star.mapMin && star.stable <= star.mapMax)
                ring(ren, cx, cy, (float)orbitPx(star, star.stable, geo.rmax), geo.flat, 5.0f, {90, 150, 255});
        } else {
            if (star.hzIn >= star.mapMin && star.hzIn <= star.mapMax)
                ring(ren, cx, cy, (float)orbitPx(star, star.hzIn, geo.rmax), geo.flat, 4.0f, {60, 200, 90});
            if (star.hzOut >= star.mapMin && star.hzOut <= star.mapMax)
                ring(ren, cx, cy, (float)orbitPx(star, star.hzOut, geo.rmax), geo.flat, 4.0f, {60, 200, 90});
            if (star.snow >= star.mapMin && star.snow <= star.mapMax)
                ring(ren, cx, cy, (float)orbitPx(star, star.snow, geo.rmax), geo.flat, 5.0f, {90, 150, 255});
        }
        if (sel >= 0) orbitRing(ren, star, star.planets[sel], geo, 3.0f, {230, 235, 255});

        auto drawPlanet = [&](size_t idx, bool front) {
            const Planet& p = star.planets[idx];
            float px, py;
            double ang;
            planetScreen(star, p, simT, geo, px, py, ang);
            if ((std::sin(ang) < 0) != front) return;
            if (p.atm > GAS_NONE && p.atm < N_GAS && p.pbar >= 0.01 && (star.moons || p.kind == ROCKY))
                dither(ren, (int)px, (int)py, p.rad + (p.pbar >= 20.0 ? 3 : 2), p.pbar >= 0.3 ? 0 : 1, mul(GASES[p.atm].col, 0.8));
            disc(ren, px, py, p.rad, p.col);
            if (p.rad >= 3) disc(ren, px - 1, py - 1, 1, mix(p.col, {255, 255, 255}, 0.5));
            if ((int)idx == sel) ring(ren, px, py, (float)(p.rad + 4), 1.0f, 2.5f, {255, 255, 255});
            std::string lb(1, p.name.empty() ? '?' : p.name[0]);
            text(ren, px + p.rad + 3, py - 4, (int)idx == sel ? C_FOCUS : Col{150, 160, 190}, lb);
        };
        for (size_t i = 0; i < star.planets.size(); ++i) drawPlanet(i, false);

        if (star.moons) {
            int rp = (int)std::clamp(5.0 + 3.0 * std::log10(star.pRadiusRE / 0.1), 5.0, 17.0);
            disc(ren, cx, cy, rp, star.col);
            if (kindOf(star.pRadiusRE) == GASG) {
                setCol(ren, mul(star.col, 0.78));
                for (int dy = -rp + 3; dy <= rp - 3; dy += 4) {
                    int dx = (int)std::floor(std::sqrt((double)rp * rp - (double)dy * dy));
                    SDL_FRect rc{std::floor(cx) - dx, std::floor(cy) + dy, (float)(2 * dx + 1), 1.0f};
                    SDL_RenderFillRect(ren, &rc);
                }
            }
            disc(ren, cx - rp / 4.0f, cy - rp / 4.0f, std::max(1, rp / 3), mix(star.col, {255, 255, 255}, 0.45));
        } else {
            int rpx = (int)std::clamp(5.0 + 3.2 * std::log10(star.R / 0.08), 5.0, 20.0);
            dither(ren, (int)cx, (int)cy, rpx + 8, 1, mul(star.col, 0.35));
            dither(ren, (int)cx, (int)cy, rpx + 4, 0, mul(star.col, 0.55));
            disc(ren, cx, cy, rpx, star.col);
            disc(ren, cx - rpx / 4.0f, cy - rpx / 4.0f, std::max(1, rpx / 3), mix(star.col, {255, 255, 255}, 0.5));
        }

        for (size_t i = 0; i < star.planets.size(); ++i) drawPlanet(i, true);

        text(ren, view.x + 6, view.y + 6, C_TITLE, star.moons ? star.pname : star.cls);
        text(ren, view.x + 6, view.y + 16, C_LABEL, star.moons ? TR(star.kindId) : fmt("%.0f K", star.T));
        text(ren, view.x + 6, view.y + 26, dyn() ? C_FOCUS : C_DIM, TR(MODES[modeIdx].name));
        float wy = view.y + 36;
        if (dyn()) {
            text(ren, view.x + 6, wy, C_DIM, star.moons ? fmt(TR(S_V_T_D), physT * 365.25) : fmt(TR(S_V_T_YR), physT));
            wy += 10;
        }
        text(ren, view.x + 6, wy, C_DIM,
             star.moons ? fmt(TR(S_V_WOB_KM), wobble * AU_M / 1000.0) : fmt(TR(S_V_WOB_RS), wobble / AU_PER_RSUN));
        if (paused) text(ren, view.x + view.w - 56, view.y + 6, C_ERR, TR(S_V_PAUSED));
        else if (SPEEDS[speedIdx] > 1) text(ren, view.x + view.w - 80, view.y + 6, C_FOCUS, fmt(TR(S_V_SPEED), SPEEDS[speedIdx]));

        float ly = view.y + view.h - 12;
        if (star.moons) {
            text(ren, view.x + 6, ly, {200, 70, 70}, TR(S_V_ROCHE));
            text(ren, view.x + 56, ly, {90, 150, 255}, TR(S_V_STABLE));
            text(ren, view.x + 160, ly, C_DIM, TR(S_V_LOGS));
        } else {
            text(ren, view.x + 6, ly, {60, 200, 90}, TR(S_V_HZ));
            text(ren, view.x + 30, ly, {90, 150, 255}, TR(S_V_SNOW));
            text(ren, view.x + 110, ly, C_DIM, TR(S_V_LOGO));
        }

        for (int i = 0; i < N_BTN; ++i) {
            std::string lb = TR(BTN_NAMES[i]);
            Col fill{28, 38, 72}, border = i == 0 ? C_FOCUS : C_BORDER, fg = i == 0 ? C_FOCUS : C_VALUE;
            if (i == 1 && planetary) lb = TR(S_B_RESET);
            else if (i == 2 && paused) { lb = TR(S_B_PLAY); fill = {70, 50, 20}; }
            else if ((i == 5 || i == 10) && sel < 0) fg = C_DIM;
            else if (i == 6 && SPEEDS[speedIdx] > 1) { fill = {70, 50, 20}; fg = C_FOCUS; }
            else if (i == 7 && dyn()) { fill = {70, 50, 20}; fg = C_FOCUS; }
            drawButton(ren, lay.btn[i], lb, fill, border, fg);
        }

        if (err.on) {
            drawError();
        } else {
            const SDL_FRect& strip = lay.strip;
            setCol(ren, {8, 10, 20});
            SDL_RenderFillRect(ren, &strip);
            setCol(ren, C_BORDER);
            SDL_RenderRect(ren, &strip);
            std::vector<std::pair<std::string, Col>> help;
            if (!notice.empty()) help.push_back({notice, C_FOCUS});
            help.push_back({TR(S_H_TAP), C_VALUE});
            help.push_back({planetary ? TR(S_H_TAP_MOON)
                                      : TR(S_H_TAP_PL), C_LABEL});
            help.push_back({TR(S_H_BTNS), C_LABEL});
            if (!lay.portrait) {
                if (planetary)
                    help.push_back({TR(S_H_MOONLIM), C_DIM});
                else
                    help.push_back({fmt(TR(S_H_LIMITS), M_MIN, M_MAX, L_MIN, L_MAX, R_MIN,
                                        R_MAX, T_MIN, T_MAX), C_DIM});
                help.push_back({TR(S_H_KEYS),
                                C_VALUE});
            }
            float y = strip.y + 4;
            for (auto& h : help)
                for (auto& ln : wrap(h.first, lay.wrapCols)) {
                    if (y + 8 > strip.y + strip.h) break;
                    text(ren, 8, y, h.second, ln);
                    y += lay.portrait ? 10.0f : 11.0f;
                }
        }

        SDL_RenderPresent(ren);
    }

    SDL_StopTextInput(window);
    if (cyrTex) SDL_DestroyTexture(cyrTex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

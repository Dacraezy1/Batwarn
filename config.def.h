#define SYSFS      "/sys/class/power_supply"
#define BATTERY    "BAT0"
#define POLL_SECS  30
#define HYSTERESIS 3

static const Level levels[] = {
	{ 20, "notify-send -u normal 'Battery low' '20% remaining'" },
	{ 10, "notify-send -u critical 'Battery very low' '10% - plug in now'" },
	{  5, "notify-send -u critical 'Battery critical' 'suspending'; sleep 5; systemctl suspend" },
};

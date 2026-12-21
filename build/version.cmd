:; if [ -z 0 ]; then #
  @echo off
  goto :WINDOWS
fi #
dayofweek=$(date +%w) #
if [ "$dayofweek" = "0" ]; then dayofweek=7; fi #
echo "#ifndef VERSION_H" #
echo "#define VERSION_H" #
echo "" #
echo "#define VERSION \"$(date +"%H:%M %d.%m.%Y")\"" #
echo "" #
echo "#define VERSION_HOUR_BCD 0x$(date +%H)" #
echo "#define VERSION_MINUTE_BCD 0x$(date +%M)" #
echo "#define VERSION_DAY_OF_MONTH_BCD 0x$(date +%d)" #
echo "#define VERSION_MONTH_BCD 0x$(date +%m)" #
echo "#define VERSION_YEAR_BCD 0x$(date +%y)" #
echo "#define VERSION_DAY_OF_WEEK_BCD 0x0${dayofweek}" #
echo "#define VERSION_YEAR $(date +%y)" #
echo "" #
echo "#endif /* VERSION_H */" #
exit 0 #

:WINDOWS
@echo off

for /f %%d in ('powershell -NoProfile -Command "[int](Get-Date).DayOfWeek"') do set dayofweek=%%d

echo #ifndef VERSION_H
echo #define VERSION_H
echo.
set _time=%TIME: =0%
if %dayofweek%==0 (set /a "dayofweek=7")
echo #define VERSION "%_time:~0,5% %date%"
echo.
echo #define VERSION_HOUR_BCD 0x%_time:~0,2%
echo #define VERSION_MINUTE_BCD 0x%_time:~3,2%
echo #define VERSION_DAY_OF_MONTH_BCD 0x%date:~0,2%
echo #define VERSION_MONTH_BCD 0x%date:~3,2%
echo #define VERSION_YEAR_BCD 0x%date:~8,2%
echo #define VERSION_DAY_OF_WEEK_BCD 0x0%dayofweek%
echo #define VERSION_YEAR %date:~8,2%
echo.
echo #endif	/* VERSION_H */

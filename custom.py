import os

Import("env")

def is_truthy(val: str) -> bool:
   return str(val).strip().lower() not in ("", "0", "false", "no", "off")

def is_disabled(env_var: str, ini_option: str) -> bool:
   if is_truthy(os.environ.get(env_var, "")):
      return True
   return is_truthy(env.GetProjectOption(ini_option, ""))


project_dir = env.subst("$PROJECT_DIR")
include_dir = os.path.join(project_dir, "include")
build_dir = os.path.join(project_dir, "build")

eeprom_custom = os.path.join(include_dir, "eeprom_custom.h")
journal_eeprom_custom = os.path.join(include_dir, "journal_eeprom_custom.h")
version_custom = os.path.join(include_dir, "version_custom.h")
version_script = os.path.join(build_dir, "version.cmd")

def generate_version_header(target, source, env):
   import os
   import subprocess
   import sys

   if not os.path.isfile(version_script):
      print(f"Script not found: {version_script}")
      env.Exit(1)

   if sys.platform.startswith("win"):
      result = subprocess.run(
         [version_script],
         cwd=project_dir,
         capture_output=True,
         text=True,
         check=True,
      )
   else:
      with open(version_script, "r", encoding="utf-8") as f:
         script_body = f.read().replace("\r\n", "\n")
      result = subprocess.run(
         ["sh", "-s"],
         input=script_body,
         cwd=project_dir,
         capture_output=True,
         text=True,
         check=True,
      )

   os.makedirs(include_dir, exist_ok=True)
   with open(version_custom, "w", encoding="utf-8", newline="\n") as f:
      f.write(result.stdout)

   print(f"Generated {version_custom}")

env.AddCustomTarget(
   name="version",
   dependencies=None,
   actions=[generate_version_header],
   title="Generate version_custom.h",
   description="Run version.cmd to generate include/version_custom.h",
)

if (
   not is_disabled("NO_CUSTOM_EEPROM", "custom_no_eeprom")
   and os.path.isfile(eeprom_custom)
   and os.path.isfile(journal_eeprom_custom)
):
   #env.Append(CPPDEFINES=["-DCUSTOM_EEPROM"])
   env.ProcessFlags("-DCUSTOM_EEPROM")

# regenerate the header on every build, VERSION=0 keeps the existing one
if (
   not env.IsCleanTarget()
   and not is_disabled("NO_CUSTOM_VERSION", "custom_no_version")
   and os.environ.get("VERSION", "") != "0"
):
   generate_version_header(None, None, env)

if (
   not is_disabled("NO_CUSTOM_VERSION", "custom_no_version")
   and os.path.isfile(version_custom)
):
   #env.Append(CPPDEFINES=["-DCUSTOM_VERSION"])
   env.ProcessFlags("-DCUSTOM_VERSION")

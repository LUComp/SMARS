# PlatformIO only compiles .ino files at the top level of its source folder,
# so this script points each environment at its own program folder:
# [env:Vacuum] builds programs/Vacuum/Vacuum.ino, and so on.
Import("env")
env.Replace(PROJECT_SRC_DIR="$PROJECT_DIR/programs/$PIOENV")

#!/bin/bash
# for Qt 5.8.0 and VariabilityWizard on Ubuntu
#================================================================================
# Copyright (c) 2018 by Variability Associates
# An Ubuntu script to make a distribution tar file
#
#================================================================================
# Copy your executable as well as this script to the directory where you
# want to create the final tar file. 
# To execute, be in the directory and pass the name of the
# executable, VariabilityWizard, as the command line parameter to this script.
#
if [ $# -ne 1 ]
then
echo "Usage: $0 <executable name>"
exit 1
fi
executable=$1
hpddesktop="HPD.desktop"
icon="hpd.png"
# Obtain the Linux flavor and version.
distro=`lsb_release -d | awk '{print $2$3$4}' | sed 's/\./_/g'`
# Create the directory that will be tarred up for distribution.
tardir=`echo $executable"_"$distro | awk '{print tolower($0)}'`
mkdir $tardir
echo "Created tar ball directory: "$tardir
# Copy executable across.
chmod u+x $executable
cp $executable $tardir
echo "Copied executable "$executable" to "$tardir
echo "Copy "$hpddesktop" and "$icon" to "$tardir
chmod u+x $hpddesktop
cp $hpddesktop $tardir
chmod u+x $icon
cp $icon $tardir
# Create the HPDVA subdirectory.
HPDVAdir=$PWD/$tardir/HPDVA
qtHPDVAdir=$PWD/HPDVA
mkdir -p $HPDVAdir/Fortran
echo "Created HPDVA Fortran subdirectory: "$HPDVAdir/Fortran" copying VA tools..."
cp -r $qtHPDVAdir/Fortran/* $HPDVAdir/Fortran
# remove all *.f90 and *.mod files
rm $HPDVAdir/Fortran/CompiledTools/*.f90
rm $HPDVAdir/Fortran/CompiledTools/*.mod
# remove all *.f from the sources
rm $HPDVAdir/Fortran/CompiledTools/Sources/*.f
# but put back all the fzpn.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp2.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp2.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp3.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp3.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp4.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp4.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp5.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp5.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp6.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp6.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp7.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp7.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp8.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp8.f
cp $qtHPDVAdir/Fortran/CompiledTools/Sources/fzp9.f $HPDVAdir/Fortran/CompiledTools/Sources/fzp9.f
# Create the HPDOW directory. -- Do not need
#HPDOWdir=$PWD/$tardir/HPDOW
#qtHPDOWdir=$PWD/$HPDOWdir
#mkdir $HPDOWdir
#echo "Created HPDOW subdirectory: "$HPDOWdir" copying OW tool..."
#cp -r $qtHPDOWdir/* $HPDOWdir
# Create the ProjectMasterFiles subdirectory. 
projectsdir=$PWD/$tardir/ProjectMasterFiles
qtprojectsdir=$PWD/ProjectMasterFiles
mkdir -p $projectsdir
echo "Created ProjectMasterFiles subdirectory: "$projectsdir" copying Project Master files..."
cp -r $qtprojectsdir/* $projectsdir
# Create the images subdirectory. 
imagesdir=$PWD/$tardir/images
qtimagesdir=$PWD/images
mkdir -p $imagesdir
echo "Created images subdirectory: "$imagesdir" copying images..."
cp -r $qtimagesdir/* $imagesdir
# Create imageformats subdirectory
imageformatsdir=$PWD/$tardir/imageformats
qtimageformatsdir=~/Qt/5.9/gcc_64/plugins/imageformats
mkdir -p $imageformatsdir
echo "Created imageformats subdirectory: "$imageformatsdir" copying imageformats..."
cp -r $qtimageformatsdir/* $imageformatsdir
# Create the HPDOpt directory.
HPDOptdir=$PWD/$tardir/HPDOpt
qtHPDOptdir=$PWD/HPDOpt
mkdir -p $HPDOptdir/Fortran
echo "Created HPDOpt Fortran subdirectory: "$HPDOptdir/Fortran" copying Opt tool..."
cp -r $qtHPDOptdir/Fortran/* $HPDOptdir/Fortran
# remove all *.f files from the Sources directory leaving the *.txt files
rm $HPDOptdir/Fortran/CompiledTools/Sources/*.f
rm $HPDOptdir/Fortran/CompiledTools/Sources/Analytical/*.f
rm $HPDOptdir/Fortran/CompiledTools/Sources/LabData/*.f
# Create the HPDM directory.
HPDMdir=$PWD/$tardir/HPDM
qtHPDMdir=$PWD/HPDM
mkdir -p $HPDMdir/Fortran/CompiledTools/Objects
echo "Created HPDM subdirectory:  copying HPDM tools..."
cp -r $qtHPDMdir/Fortran/CompiledTools/Objects/* $HPDMdir/Fortran/CompiledTools/Objects/
# Create the libs directory.
libsdir=$PWD/$tardir/libs
mkdir $libsdir
echo "Created libs directory: "$libsdir
# Copy all dependencies across to the tar directory.
echo "Copying dependencies..."
for dep in `ldd ./$executable | awk '{print $3}' | grep -v "("`
do
cp $dep $libsdir
echo "Copied dependency "$dep" to "$libsdir
done
# Create the fonts directory and copy fonts across. You
# will obviously need to assign the directory path leading
# to your fonts to "fontdir", e.g. /home/you/qt/lib/fonts
#qtfontsdir=~/QtSDK/QtSources/5.8.0/lib/fonts
#fontsdir=$PWD/$tardir/fonts
#mkdir $fontsdir
#echo "Created fonts directory: "$fontsdir" copying fonts..."
#cp -r $qtfontsdir/* $fontsdir
# You will need to change this to point to wherever libqxcb.so lives on your installed qt.
#qtplatformplugin=~/Qt/5.9/gcc_64/plugins/platforms
qtplatformplugin=~/Qt/5.8/gcc_64/plugins/platforms
#qtplatformplugin=~/QtSDK/Desktop/Qt/5.8.0/gcc/plugins
qtplatformplugindir=$tardir/platforms
mkdir $qtplatformplugindir
echo "Created platforms directory: "$qtplatformplugindir
cp -r $qtplatformplugin/* $qtplatformplugindir
echo "Copied platform "$qtplatformplugin" to "$qtplatformplugindir
# Also copy the platform directories to the top level
cp -r $qtplatformplugin/* $tardir
## Create the script to fix xcb dependencies.
fixscript=$qtplatformplugindir/fixdep.sh
echo "Creating fixdep script: "$fixscript
echo "#!/bin/sh" >> $fixscript
echo "" >> $fixscript
echo "#================================================================================" >> $fixscript
echo "# Copyright (c) 2012 - 2013 by William Hallatt." >> $fixscript
echo "#" >> $fixscript
echo "# This script is free software: you can redistribute it and/or modify it under" >> $fixscript
echo "# the terms of the GNU General Public License as published by the Free Software" >> $fixscript
echo "# Foundation, either version 3 of the License, or (at your option) any later" >> $fixscript
echo "# version." >> $fixscript
echo "#" >> $fixscript
echo "# This script is distributed in the hope that it will be useful, but WITHOUT" >> $fixscript
echo "# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS" >> $fixscript
echo "# FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details." >> $fixscript
echo "#" >> $fixscript
echo "# You should have received a copy of the GNU General Public License along with" >> $fixscript
echo "# this script (GNUGPL.txt). If not, see" >> $fixscript
echo "#" >> $fixscript
echo "# <http://www.gnu.org/licenses/>" >> $fixscript
echo "#" >> $fixscript
echo "# Should you wish to contact me for whatever reason, please do so via:" >> $fixscript
echo "#" >> $fixscript
echo "# <http://www.goblincoding.com/contact>" >> $fixscript
echo "#" >> $fixscript
echo "#================================================================================" >> $fixscript
echo "" >> $fixscript
echo "# This script will install all \"not found\" dependencies for ALL libraries " >> $fixscript
echo "# that exist within the directory from where it is executed. " >> $fixscript
echo "" >> $fixscript
echo "# All of the packages thus installed can be removed through running the generated " >> $fixscript
echo "# \"removedep.sh\" script if you wish to undo these changes." >> $fixscript
echo "" >> $fixscript
echo "removescript=removedep.sh" >> $fixscript
echo "> \$removescript" >> $fixscript
echo "echo \"#!/bin/sh\" >> \$removescript" >> $fixscript
echo "" >> $fixscript
echo "# For each library in this directory..." >> $fixscript
echo "for lib in \`ls -F | grep -v @ | grep *.so\`" >> $fixscript
echo "do" >> $fixscript
echo " # Determine the dependencies, find only those that are not on the system, exclude all Qt5 libraries," >> $fixscript
echo " # print the name of the library (not full path) and extract the package name from the .so name itself." >> $fixscript
echo " lddquery=\`ldd \$lib | grep -i \"not found\" | grep -i -v qt5 | awk '{print \$1}' | sed 's/\\(^.*\\)\\.so.*\$/\\1/'\`" >> $fixscript
echo " #echo \$lddquery" >> $fixscript
echo "" >> $fixscript
echo " echo \"Installing dependencies for library: \"\$lib" >> $fixscript
echo " #echo \$lib" >> $fixscript
echo "" >> $fixscript
echo " for dep in \$lddquery" >> $fixscript
echo " do" >> $fixscript
echo " echo \"Found dependency: \"\$dep" >> $fixscript
echo "" >> $fixscript
echo " # Query apt-cache for the relevant package, excluding dev and dbg versions." >> $fixscript
echo " packagequery=\`apt-cache search \$dep | grep -v dev | grep -v dbg | awk '{print \$1}'\`" >> $fixscript
echo " echo \"Querying package list for: \"$packagequery" >> $fixscript
echo "" >> $fixscript
echo " sudo apt-get install \$packagequery" >> $fixscript
echo " echo \"Installing: \"\$packagequery" >> $fixscript
echo " echo \"sudo apt-get remove \$packagequery\" >> \$removescript" >> $fixscript
echo " done" >> $fixscript
echo "done" >> $fixscript
echo "" >> $fixscript
echo "chmod u+x \$removescript" >> $fixscript
chmod u+x $fixscript
# Edit this script to add whatever other additional plugins your application
# requires.
# Adding shared libraries from the Intel Fortran compiler
#InterOptdir=/opt/intel/composer_xe_2015.2.164/compiler/lib/intel64/
#cp libif* $tardir/libs
# Create the run script.
execscript=$tardir/"run$executable.sh"
echo "Created run script: "$execscript
echo "#!/bin/sh" > $execscript
echo "export LD_LIBRARY_PATH="$LD_LIBRARY_PATH":\`pwd\`/libs" >> $execscript
echo "export QT_QPA_FONTDIR=\`pwd\`/fonts" >> $execscript
echo "./$executable" >> $execscript
# Make executable.
chmod u+x $execscript
# Create a README
echo "Creating README..."
readme=$tardir/README
echo "================================================================================" >> $readme
echo "Please launch $executable via" >> $readme
echo "" >> $readme
echo " $execscript" >> $readme
echo "" >> $readme
echo "If you run into any trouble regarding dependencies, all you need to do is to" >> $readme
echo "run " >> $readme
echo " $fixscript " >> $readme
echo "" >> $readme
echo "in order to automatically resolve dependencies on your behalf " >> $readme
echo "(note that you will need administrator privileges for this as this script will" >> $readme
echo "download the necessary libraries for your platform). " >> $readme
echo "" >> $readme
echo "Should you wish to contact me for whatever reason, please do so via:" >> $readme
echo "" >> $readme
echo " <http://www.goblincoding.com/contact>" >> $readme
echo "" >> $readme
echo "================================================================================" >> $readme
echo "Creating tar..."
tar -zcvf $tardir".tar" $tardir
echo "Cleaning up..."
##rm -rf $tardir
echo "Done!"

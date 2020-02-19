#!/bin/bash
source /opt/intel/bin/compilervars.sh intel64 
cd /usr/local/bin/variabilitywizard_ubuntu16_04_2lts
export QT_QPA_PLATFORM_PLUGIN_PATH=/usr/local/bin/variabilitywizard_ubuntu16_04_2lts/platforms
export LD_LIBRARY_PATH=/usr/local/bin/variabilitywizard_ubuntu16_04_2lts:/usr/local/bin/variabilitywizard_ubuntu16_04_2lts/platforms:/usr/local/bin/variabilitywizard_ubuntu16_04_2lts/lib:$LD_LIBRARY_PATH
/usr/local/bin/variabilitywizard_ubuntu16_04_2lts/VariabilityWizard


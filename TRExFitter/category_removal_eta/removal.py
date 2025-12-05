import re

# Read the config file
config_path = "blind_complete_tty_except_wty_PS_Cat_subCat_updated.config"  # Replace with your actual file path
with open(config_path, "r") as file:
    lines = file.readlines()

# Define the keywords to check
valid_keywords = ("Systematic", "UnfoldingSystematic", "Title", "NuisanceParameter")

# Process each line
updated_lines = []
for line in lines:
    # Check if the line contains any of the required keywords
    if any(keyword + ':' in line for keyword in valid_keywords):
        # Apply the replacements only if the line matches the conditions
        line = re.sub(r'(?<=("))CategoryReduction_', '', line)  # Remove only the prefix
        line = re.sub(r'("weight_bTagSF_DL1r_77_|bTagSF_DL1r_77_)', 'bTagSF_', line)  # Standardize bTagSF
        line = re.sub(r'(?<=("))leptonSF_', '', line)  # Remove only the prefix
        line = re.sub(r'(?<=("))JET_EffectiveNP_', 'JET_', line)  # Standardize JET_EffectiveNP
        line = re.sub(r'(?<=("))JET_JER_EffectiveNP_', 'JET_JER_', line)
        line = re.sub(r'(?<=("))tty_decay_PDF_', 'tty_decay_PDF-', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))tty_decay_LO_', 'tty_decay_', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_NonClosure_', 'JET_EtaIntercalibration_', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))bTagSF_extrapolation_from_charm', 'bTagSF_extrapola_from_charm', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_2018data', 'JET_#etaIntercalibration_2018data', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_highE'   , 'JET_#etaIntercalibration_highE', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_negEta', 'JET_#etaIntercalibration_-#eta', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_posEta', 'JET_#etaIntercalibration_+#eta', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_Modelling', 'JET_#etaIntercalibration_Modelling', line)  # Fix the lookbehind syntax
        line = re.sub(r'(?<=("))JET_EtaIntercalibration_TotalStat', 'JET_#etaIntercalibration_TotalStat', line)  # Fix the lookbehind syntax

    updated_lines.append(line)

# Write back the modified content
with open(config_path, "w") as file:
    file.writelines(updated_lines)

print("Config file updated successfully!")


# ===============================
# COMPLETE DATA CLEANING PIPELINE (SIMPLIFIED FEATURE CONSTRUCTION)
# ===============================

import pandas as pd
import numpy as np
from google.colab import files

# 1️⃣ Upload CSV dataset
uploaded = files.upload()
file_name = list(uploaded.keys())[0]

# 2️⃣ Load CSV
df = pd.read_csv(file_name)
print("Original shape:", df.shape)
print("Columns:", df.columns.tolist())

# ===============================
# STEP 1: TEMPORAL FILTERING
# ===============================
DATE_COLUMN = 'Date'  # 🔴 change if needed
FILTER_YEAR = 2025

if DATE_COLUMN not in df.columns:
    raise ValueError(f"Column '{DATE_COLUMN}' not found. Check spelling.")

df[DATE_COLUMN] = pd.to_datetime(df[DATE_COLUMN], errors='coerce')
df = df.dropna(subset=[DATE_COLUMN])
df = df[df[DATE_COLUMN].dt.year == FILTER_YEAR]
print(f"After temporal filtering ({FILTER_YEAR}): {len(df)} rows")

# ===============================
# STEP 2: IMPUTATION / REMOVE BLANK SPACES
# ===============================
for col in df.select_dtypes(include='object').columns:
    df[col] = df[col].astype(str).str.strip()
df.replace('', pd.NA, inplace=True)
df.dropna(how='all', inplace=True)
print(f"After removing blank spaces / empty rows: {len(df)} rows")

# ===============================
# STEP 3: DEDUPLICATION
# ===============================
df = df.drop_duplicates()
print(f"After deduplication: {len(df)} rows")

# ===============================
# STEP 4: LABEL HARMONIZATION (CORE COLUMNS)
# ===============================
CORE_COLUMNS = ['Gender', 'Smoking_Status']  # 🔴 add other categorical columns if needed
for col in CORE_COLUMNS:
    if col in df.columns:
        df[col] = df[col].str.lower().str.replace(r'[^a-z0-9]', '', regex=True)
        df[col] = df[col].replace({
            'm': 'male', 'male': 'male',
            'f': 'female', 'female': 'female',
            'smoker': 'smoker', 'nonsmoker': 'nonsmoker', 'non-smoker': 'nonsmoker'
        })
print("Label harmonization done for core columns")

# ===============================
# STEP 5: FEATURE CONSTRUCTION (6-7 NEW FEATURES)
# ===============================
# 1-3️⃣ Date-related features
df['Year'] = df[DATE_COLUMN].dt.year
df['Month'] = df[DATE_COLUMN].dt.month
df['Weekday'] = df[DATE_COLUMN].dt.day_name()

# 4️⃣ BMI category
def bmi_category(bmi):
    if pd.isna(bmi):
        return None
    if bmi < 18.5:
        return 'Underweight'
    elif bmi < 25:
        return 'Normal'
    elif bmi < 30:
        return 'Overweight'
    else:
        return 'Obese'
df['BMI_Category'] = df['BMI'].apply(bmi_category)

# 5️⃣ Blood Pressure Category
def bp_category(sys, dia):
    if pd.isna(sys) or pd.isna(dia):
        return None
    if sys < 120 and dia < 80:
        return 'Normal'
    elif sys < 130 and dia < 80:
        return 'Elevated'
    elif sys < 140 or dia < 90:
        return 'Hypertension_Stage1'
    else:
        return 'Hypertension_Stage2'
df['BP_Category'] = df.apply(lambda row: bp_category(row['Systolic_BP'], row['Diastolic_BP']), axis=1)

# 6️⃣ Heart Rate Status
df['HR_Status'] = df['Resting_HR'].apply(lambda x: 'Normal' if pd.notna(x) and 60 <= x <= 100 else 'Abnormal')

# 7️⃣ Activity Level (based on Daily Steps)
df['Activity_Level'] = df['Daily_Steps'].apply(lambda x: 'Low' if pd.isna(x) else ('Moderate' if x < 10000 else 'High'))

print("Feature construction completed (7 new features)")

# ===============================
# STEP 6: SAVE CLEANED DATASET
# ===============================
output_file = "dataset_cleaned_full_pipeline.csv"
df.to_csv(output_file, index=False)
files.download(output_file)

print("Data cleaning pipeline completed. Cleaned dataset downloaded.")

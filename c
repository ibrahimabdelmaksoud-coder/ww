%%writefile app.py
import streamlit as st
import pandas as pd
from datetime import date
import os

# إعدادات الصفحة
st.set_page_config(page_title="مدير مهام الكهرباء", layout="wide", page_icon="⚡")

# بيانات تجريبية
ENGINEERS = ["م. أحمد (Site Eng)", "م. خالد (Site Eng)"]
FOREMEN = ["علي (فورمان)", "سعيد (فورمان)", "مصطفى (فورمان)"]
LABOR_SKILLED = ["حسن (كهربائي)", "محمود (توصيلات)", "إبراهيم (تركيبات)"]
LABOR_HELPER = ["كومار (مساعد)", "راجو (مساعد)", "عثمان (مساعد)"]
ACTIVITIES = [
    "EL-101: تمديد مواسير (Conduits) بالسقف",
    "EL-102: سحب أسلاك (Wire Pulling)",
    "EL-103: تركيب علب المفاتيح (Back Boxes)",
    "EL-104: تركيب لوحات التوزيع (DB Installation)",
    "EL-105: اختبار الكابلات (Megger Test)"
]
TASKS_FILE = 'site_tasks.csv'

def load_tasks():
    if os.path.exists(TASKS_FILE):
        return pd.read_csv(TASKS_FILE)
    else:
        return pd.DataFrame(columns=['Task_ID', 'Date', 'Engineer', 'Foreman', 'Activity', 'Skilled_Workers', 'Helpers', 'Notes', 'Status', 'Progress'])

# القائمة الجانبية
st.sidebar.title("👷‍♂️ نظام الموقع")
user_role = st.sidebar.radio("تسجيل الدخول بصلاحية:", ["مهندس الموقع", "الفورمان"])
df_tasks = load_tasks()

# --- واجهة المهندس ---
if user_role == "مهندس الموقع":
    st.title("👨‍💻 تعيين المهام (Engineer View)")
    with st.form("assign_task"):
        c1, c2 = st.columns(2)
        with c1:
            eng = st.selectbox("اسم المهندس", ENGINEERS)
            frm = st.selectbox("الفورمان المسؤول", FOREMEN)
            act = st.selectbox("النشاط", ACTIVITIES)
        with c2:
            sk = st.multiselect("الصنايعية", LABOR_SKILLED)
            hlp = st.multiselect("المساعدين", LABOR_HELPER)
            nte = st.text_area("ملاحظات")
        if st.form_submit_button("إرسال المهمة"):
            new_task = {
                'Task_ID': len(df_tasks)+1, 'Date': date.today(), 'Engineer': eng, 'Foreman': frm,
                'Activity': act, 'Skilled_Workers': ",".join(sk), 'Helpers': ",".join(hlp),
                'Notes': nte, 'Status': 'New', 'Progress': '0%'
            }
            pd.DataFrame([new_task]).to_csv(TASKS_FILE, mode='a', header=not os.path.exists(TASKS_FILE), index=False)
            st.success("تم الإرسال!")
            st.rerun()
    
    st.write("---")
    st.subheader("سجل المهام المرسلة")
    if os.path.exists(TASKS_FILE): st.dataframe(pd.read_csv(TASKS_FILE))

# --- واجهة الفورمان ---
elif user_role == "الفورمان":
    st.title("👷 مهامي (Foreman View)")
    my_name = st.selectbox("اختر اسمك:", FOREMEN)
    st.markdown(f"### المهام المسندة لـ: {my_name}")
    
    if not df_tasks.empty:
        my_tasks = df_tasks[df_tasks['Foreman'] == my_name]
        if my_tasks.empty: st.info("لا توجد مهام جديدة.")
        else:
            for idx, row in my_tasks.iterrows():
                with st.expander(f"{row['Activity']} - {row['Status']}"):
                    st.write(f"**ملاحظات:** {row['Notes']}")
                    st.write(f"**العمال:** {row['Skilled_Workers']}")
                    c_a, c_b = st.columns(2)
                    with c_a: stat = st.selectbox("الحالة", ["New", "In Progress", "Completed"], key=f"s_{idx}", index=["New", "In Progress", "Completed"].index(row['Status']))
                    with c_b: prog = st.slider("إنجاز %", 0, 100, int(str(row['Progress']).replace('%','')), key=f"p_{idx}")
                    if st.button("تحديث", key=f"b_{idx}"):
                        df_tasks.loc[df_tasks['Task_ID']==row['Task_ID'], 'Status'] = stat
                        df_tasks.loc[df_tasks['Task_ID']==row['Task_ID'], 'Progress'] = f"{prog}%"
                        df_tasks.to_csv(TASKS_FILE, index=False)
                        st.success("تم التحديث!")
                        st.rerun()

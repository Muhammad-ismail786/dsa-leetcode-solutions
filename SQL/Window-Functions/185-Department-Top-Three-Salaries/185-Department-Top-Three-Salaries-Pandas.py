import pandas as pd

def top_three_salaries(employee: pd.DataFrame, department: pd.DataFrame) -> pd.DataFrame:

    employee["salary_rank"] = (
        employee.groupby("departmentId")["salary"]
        .rank(method="dense", ascending=False)
    )

    result = employee[employee["salary_rank"] <= 3]

    result = result.merge(
        department,
        left_on="departmentId",
        right_on="id",
        suffixes=("", "_department")
    )

    result = result.rename(columns={
        "name_department": "Department",
        "name": "Employee",
        "salary": "Salary"
    })

    return result[["Department", "Employee", "Salary"]]

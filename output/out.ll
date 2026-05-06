; ModuleID = 'dsl_module'
source_filename = "dsl_module"

@.str = private unnamed_addr constant [4 x i8] c"%d\0A\00", align 1

declare i32 @printf(i8*, ...)

define i32 @main() {
entry:
  %a = alloca i32, align 4
  store i32 10, i32* %a, align 4
  %b = alloca i32, align 4
  store i32 20, i32* %b, align 4
  %c = alloca i32, align 4
  %1 = load i32, i32* %a, align 4
  %2 = load i32, i32* %b, align 4
  %3 = mul nsw i32 %2, 2
  %4 = add nsw i32 %1, %3
  store i32 %4, i32* %c, align 4
  %d = alloca i32, align 4
  %5 = load i32, i32* %c, align 4
  %6 = sub nsw i32 %5, 5
  store i32 %6, i32* %d, align 4
  %7 = load i32, i32* %c, align 4
  %8 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @.str, i32 0, i32 0), i32 %7)
  %9 = load i32, i32* %d, align 4
  %10 = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @.str, i32 0, i32 0), i32 %9)
  ret i32 0
}

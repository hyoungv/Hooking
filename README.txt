HookingTest — 실행 안내 

목적:
 TargetApp.exe의 MessageBox 호출을 후킹해서 메시지를 변경하고, hook_log.txt에 원본 텍스트와 타임스탬프를 기록합니다.
 run_injector.bat 파일을 더블클릭만으로 동작을 확인할 수 있습니다.

구성파일:
 - TargetApp.exe      : 테스트 대상 앱 (MessageBox "Hello World!")
 - HookDll.dll        : 인젝션되어 MessageBox를 후킹하는 DLL
 - Injector.exe       : TargetApp.exe를 생성하고 HookDll.dll을 인젝션하는 프로그램
 - run_injector.bat   : 더블클릭으로 Injector 실행
 - hook_log.txt       : 실행 시 자동 생성되는 로그 파일(원본 메시지 기록)
 - README.txt         : 이 파일

실행 방법:
 1. ZIP 파일을 압축 해제합니다.
 2. bin 폴더로 이동합니다. 
 3. run_injector.bat 을 더블클릭합니다. 
 4. TargetApp의 MessageBox가 뜹니다. 메시지 텍스트가 "후킹: 실행 확인"으로 바뀌었는지 확인하세요.
 5. 같은 폴더의 hook_log.txt 파일을 메모장으로 열어 "Original: HelloWorld!" 와 타임스탬프가 기록되어 있는지 확인하세요.

주의사항:
 - 이 실습은 교육용이며 Win32(32-bit) 빌드용입니다. 64-bit 환경에서는 x64로 재빌드 필요.
 - 관리자 권한이 필요할 수 있습니다. 에러 발생 시 관리자 권한으로 실행해 보세요.
- 일부 안티바이러스/EDR 솔루션은 DLL 인젝션을 악성으로 판단할 수 있습니다.


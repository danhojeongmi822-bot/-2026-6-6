import sys
from pypdf import PdfReader

sys.stdout.reconfigure(encoding='utf-8')

reader = PdfReader(r'C:\Users\cheng\Desktop\蓝桥杯省赛\16届省赛\16+第十六届省赛（第一次）_米醋工作室\16 第十六届省赛（第一次）_米醋工作室\doc\SCMA_16P1D.pdf')
print(f'Pages: {len(reader.pages)}')

for i, page in enumerate(reader.pages):
    text = page.extract_text()
    print(f'\n=== Page {i+1} ===')
    if text:
        # 清理文本，只保留ASCII和常见字符
        cleaned_text = ''.join(char for char in text if ord(char) < 128 or char.isspace() or char.isprintable())
        print(cleaned_text[:2000] if len(cleaned_text) > 2000 else cleaned_text)
    else:
        print('[No text extracted]')
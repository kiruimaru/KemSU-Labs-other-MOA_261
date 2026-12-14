from pathlib import Path
from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_SHAPE
from pptx.util import Inches, Pt

OUT = Path(__file__).resolve().parent


def text(s, value, x, y, w, h, size=24, color='18252B', bold=False):
    tf = s.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h)).text_frame
    tf.word_wrap = True
    for i, line in enumerate(value.split('\n')):
        p = tf.paragraphs[0] if i == 0 else tf.add_paragraph()
        p.text = line
        p.font.name = 'Liberation Sans'
        p.font.size = Pt(size)
        p.font.bold = bold
        p.font.color.rgb = RGBColor.from_string(color)
        p.space_after = Pt(14)


def rect(s, x, y, w, h, color):
    a = s.shapes.add_shape(MSO_SHAPE.RECTANGLE, Inches(x), Inches(y), Inches(w), Inches(h))
    a.fill.solid()
    a.fill.fore_color.rgb = RGBColor.from_string(color)
    a.line.fill.background()


COMM = [
    ('What is business communication?',
     [('Meaning', 'Sharing information in a professional setting.'), ('Purpose', 'To coordinate work, solve problems and make decisions.'), ('People', 'Colleagues, managers, customers and partners.')],
     'Good communication helps people work towards a shared goal.',
     'Business communication means sharing information at work. People communicate with colleagues, managers, customers and partners. They do this to organise tasks, solve problems and make decisions.',
     'Определение, цели и участники делового общения.'),
    ('Three types of communication',
     [('Oral', 'Meetings, phone calls and video calls. Useful for quick discussion.'), ('Written', 'Emails, reports and messages. Useful for keeping a record.'), ('Nonverbal', 'Gestures, facial expressions and posture. They can affect meaning.')],
     'Choose the type that fits your purpose and audience.',
     'There are three common types of communication. Oral communication includes meetings and phone calls. Written communication includes emails and reports. Nonverbal communication includes gestures and facial expressions. These types often work together.',
     'Устная, письменная и невербальная коммуникация. Приведи примеры.'),
    ('How a message travels',
     [('1. Sender', 'Puts an idea into words. This is encoding.'), ('2. Channel', 'Carries the message, for example by email.'), ('3. Receiver', 'Interprets the message. This is decoding.'), ('4. Feedback', 'Responds and checks understanding.')],
     'Sender > message through a channel > receiver > feedback',
     'First, the sender encodes an idea into a message. The message travels through a channel such as email. The receiver decodes it and gives feedback. For example, a colleague can confirm a deadline. Barriers can affect this process.',
     'Encoding — формулирование сообщения; decoding — понимание. Feedback — обратная связь.'),
    ('Why misunderstandings happen',
     [('Language', 'Jargon or vague instructions. Use plain language.'), ('Culture', 'Different expectations about behaviour. Ask instead of assuming.'), ('Attention', 'Noise, stress or distractions. Choose a suitable time and place.')],
     'A barrier makes a message harder to understand.',
     'Communication barriers can cause misunderstandings. Technical words may be unfamiliar to the listener. Cultural differences can influence expectations. Noise and stress can make listening difficult. We can reduce barriers by using simple words and checking understanding.',
     'Языковые и культурные барьеры, помехи вниманию. Объясни способы решения.'),
    ('Four useful habits',
     [('Be clear', 'State your purpose. Give the necessary details.'), ('Be respectful', 'Use a polite tone. Consider the other person.'), ('Listen actively', 'Pay attention. Ask relevant questions.'), ('Check meaning', 'Summarise key points. Confirm the next step.')],
     'Clear words + active listening + feedback = better understanding.',
     'Good communication starts with a clear purpose. Give the details the other person needs and use a respectful tone. Active listening means paying attention and asking relevant questions. Finally, confirm what will happen next.',
     'Ясность, уважение, активное слушание и проверка понимания.'),
    ('A clear request in practice',
     [('Too vague', 'Send me the file soon.\n\nWhich file? What deadline?'), ('More useful', 'Please email the biology report as a PDF by 3 p.m. on Friday.'), ('Feedback', 'Sure. I will send the PDF by 3 p.m. on Friday.')],
     'Specify the task, format and deadline. Then confirm.',
     'The request Send me the file soon is unclear. A better request names the biology report, the PDF format and an exact deadline. The reply confirms the task. This reduces the chance of a mistake.',
     'Сравни расплывчатую просьбу с точным заданием и подтверждением.'),
    ('Key takeaways',
     [('Choose', 'Use a suitable channel for your message.'), ('Explain', 'Be clear, complete and respectful.'), ('Confirm', 'Listen carefully and check understanding.')],
     'Thank you for listening. Do you have any questions?',
     'To sum up, business communication helps people work together. Choose a suitable channel, make your message clear and listen carefully. Feedback helps us check understanding and agree on the next step. Thank you for listening.',
     'Заключение: канал, понятное сообщение и обратная связь.')
]

ETIQ = [
    ('What is business etiquette?',
     [('Meaning', 'Shared expectations for polite professional behaviour.'), ('Purpose', 'To show respect and make cooperation easier.'), ('Context', 'Rules can vary between workplaces and cultures.')],
     'Etiquette is about respect, not just formal rules.',
     'Business etiquette means the rules and manners used in professional situations. It helps us show respect and build trust. Expectations are not the same everywhere. Consider the workplace, the situation and the people involved.',
     'Определение этикета. Правила зависят от ситуации и культуры.'),
    ('Greetings and first impressions',
     [('Introduce yourself', 'Say your name and role.\nHello, I am Alex, a biology student.'), ('Use suitable names', 'Start politely. Ask how the person prefers to be addressed.'), ('Respect boundaries', 'Keep a comfortable distance. Do not assume physical contact is welcome.')],
     'A professional introduction can be friendly and simple.',
     'A good first impression begins with a polite greeting. Introduce yourself clearly and explain your role. Use a suitable name or title, and ask if you are unsure. Personal space and greetings can differ, so do not assume everyone welcomes a handshake.',
     'Приветствие, представление, обращение и личные границы.'),
    ('Everyday workplace behaviour',
     [('Be reliable', 'Arrive on time. Warn others early if you are delayed.'), ('Be considerate', 'Respect shared spaces. Keep noise at a reasonable level.'), ('Be responsible', 'Meet deadlines. Admit mistakes and help correct them.')],
     'Small daily actions build professional trust.',
     'Arrive on time and meet agreed deadlines. If you are delayed, inform others early. Respect shared spaces and take responsibility for mistakes. These habits make us reliable colleagues.',
     'Пунктуальность, уважение к общему пространству и ответственность.'),
    ('Etiquette in meetings',
     [('Before', 'Read the agenda. Prepare questions. Check your connection for online meetings.'), ('During', 'Listen without interrupting. Keep comments relevant. Avoid background noise.'), ('After', 'Confirm decisions. Record tasks and deadlines. Complete your agreed actions.')],
     'Respect other people\'s time and let everyone contribute.',
     'Before a meeting, read the agenda and prepare. During the meeting, listen carefully and avoid interrupting. In an online meeting, mute your microphone when background noise is a problem. Afterwards, confirm tasks and deadlines.',
     'Поведение до встречи, во время неё и после.'),
    ('Email and phone etiquette',
     [('Email', 'Use a clear subject line. Add a greeting and a polite closing. Check recipients and attachments.'), ('Phone', 'Introduce yourself. Ask if it is a convenient time. Speak clearly and confirm key details.')],
     'Use a professional tone and protect confidential information.',
     'Professional emails need a clear subject line, a greeting and a polite closing. Check recipients and attachments before sending. On the phone, introduce yourself and ask whether it is a good time to talk. Protect confidential information.',
     'Правила писем и звонков. Конфиденциальность.'),
    ('Working across cultures',
     [('Observe', 'Notice how people greet, take turns and make requests.'), ('Ask', 'How would you prefer us to organise the meeting?'), ('Adapt', 'Respect individual preferences. Avoid stereotypes about nationalities.')],
     'Cultural knowledge is a starting point, not a rule for every person.',
     'People may have different expectations about greetings, directness and time. Observe, ask polite questions and adapt. Do not judge a person only by nationality. Individual preferences and workplace rules also matter.',
     'Наблюдай, спрашивай и адаптируйся. Избегай стереотипов.'),
    ('A polite disagreement',
     [('Avoid', 'You are wrong. This idea is bad.\n\nThis attacks the person instead of discussing the problem.'), ('Try', 'I see your point, but I am concerned about the deadline. Could we consider another option?')],
     'Discuss the idea respectfully and suggest a constructive next step.',
     'Business etiquette does not mean agreeing with everything. We can disagree politely. Explain the specific concern instead of attacking a person, and suggest another option. To sum up, respect and reliability are the basis of professional behaviour. Thank you for listening.',
     'Сравни грубое и вежливое несогласие. Заверши выводом.')
]


def build(filename, title, subtitle, accent, content, further):
    prs = Presentation()
    prs.slide_width, prs.slide_height = Inches(13.333), Inches(7.5)
    slides = [(title, [], '', 'Today I would like to talk about ' + title.lower() + '. ' + subtitle,
               'Вступление: назови тему и кратко обозначь содержание.')] + content + [
        ('Sources and further reading', [('Course programme', 'KemSU, Foreign Language, 2026. Sections 3-5.'),
         ('Further reading', further)], 'Examples were created for learning purposes.',
         'The topic follows the KemSU course programme. Other resources are listed for further reading. The examples are illustrative, not quotations.',
         'Программа — основа выбора темы. Остальные ресурсы — для дополнительного чтения.')]
    guide = ['# ' + title, '', 'Текст также находится в заметках докладчика PowerPoint.', '']
    for num, (heading, cards, takeaway, speech, ru) in enumerate(slides, 1):
        s = prs.slides.add_slide(prs.slide_layouts[6])
        s.background.fill.solid()
        s.background.fill.fore_color.rgb = RGBColor.from_string('F7F9FC')
        rect(s, 0, 0, .15, 7.5, accent)
        text(s, 'KEMSU / ENGLISH', .6, .3, 10, .4, 13, '52646D', True)
        text(s, title.upper(), .6, 6.95, 10.5, .3, 11, '52646D')
        text(s, f'{num:02d} / 09', 11.7, 6.95, 1.1, .3, 11, '52646D')
        if num == 1:
            rect(s, 9.5, 0, 3.833, 6.75, accent)
            text(s, title, .7, 1.5, 8.3, 1.9, 46, bold=True)
            text(s, subtitle, .75, 3.7, 7.8, 1.3, 25, '52646D')
            text(s, '01' if content is COMM else '02', 9.85, 2, 3, 1.7, 88, 'FFFFFF', True)
            text(s, 'BUSINESS\nENGLISH', 9.9, 4.5, 3, 1.1, 22, 'FFFFFF', True)
        else:
            text(s, heading, .65, .95, 12, 1, 34, bold=True)
            width = 11.9 / len(cards)
            for i, (label, body) in enumerate(cards):
                x = .7 + i * width
                rect(s, x, 2.3, width - .28, .06, accent)
                text(s, label, x, 2.6, width - .35, .8, 23, accent, True)
                text(s, body, x, 3.45, width - .4, 2.4, 21 if len(cards) < 4 else 19)
            rect(s, .7, 6.1, 11.9, .025, 'D8E1E5')
            text(s, takeaway, .7, 6.3, 11.9, .55, 18, '52646D')
        s.notes_slide.notes_text_frame.text = 'ENGLISH SPEAKER NOTES\n' + speech + '\n\nПОЯСНЕНИЕ НА РУССКОМ\n' + ru
        guide += [f'## {num}. {heading}', '', speech, '', '**По-русски:** ' + ru, '']
    prs.save(OUT / (filename + '.pptx'))
    (OUT / (filename + '_notes.md')).write_text('\n'.join(guide), encoding='utf-8')


if __name__ == '__main__':
    build('01_Business_Communication', 'Business Communication',
          'Clear messages. Active listening. Better teamwork.', '087E8B', COMM,
          'OpenStax: Organizational Behavior. Chapter 11: Communication.\nopenstax.org')
    build('02_Business_Etiquette', 'Business Etiquette',
          'Respectful behaviour in professional situations.', 'A43152', ETIQ,
          'Purdue OWL: Email Etiquette.\nowl.purdue.edu\nEmily Post: Business Etiquette.\nemilypost.com')
    print('Created two presentations with 9 slides each.')
